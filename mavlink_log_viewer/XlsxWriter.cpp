#include "XlsxWriter.h"
#include <QDateTime>
#pragma execution_character_set("utf-8")

const int kFlushThreshold = 256 * 1024;
quint32 crcTableEntry(quint32 index)
{
    static quint32 table[256];
    static bool ready = false;
    if (!ready)
    {
        for (quint32 i = 0; i < 256; ++i)
        {
            quint32 c = i;
            for (int k = 0; k < 8; ++k)
                c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        ready = true;
    }
    return table[index];
}

// crc 以 0xFFFFFFFF 为初值, 最后再取反
quint32 crc32Update(quint32 crc, const char *data, int size)
{
    for (int i = 0; i < size; ++i)
        crc = crcTableEntry((crc ^ quint8(data[i])) & 0xFF) ^ (crc >> 8);
    return crc;
}

void putU16(QByteArray &buf, quint16 v)
{
    buf.append(char(v & 0xFF));
    buf.append(char((v >> 8) & 0xFF));
}

void putU32(QByteArray &buf, quint32 v)
{
    for (int i = 0; i < 4; ++i)
        buf.append(char((v >> (8 * i)) & 0xFF));
}

QString xmlEscaped(const QString &text)
{
    QString out;
    out.reserve(text.size());
    for (int i = 0; i < text.size() && out.size() < 32000; ++i)
    {
        const QChar c = text.at(i);
        switch (c.unicode())
        {
        case '&':  out += "&amp;";  break;
        case '<':  out += "&lt;";   break;
        case '>':  out += "&gt;";   break;
        case '"':  out += "&quot;"; break;
        default:
            if (c.unicode() < 0x20 && c != QLatin1Char('\t')
                && c != QLatin1Char('\n') && c != QLatin1Char('\r'))
                break;                       // 控制字符会让 Excel 报文件损坏
            out += c;
            break;
        }
    }
    return out;
}

QString cellName(uint32_t row, uint32_t col)
{
    QString name;
    for (;;)
    {
        name.prepend(QChar('A' + col % 26));
        if (col < 26)
            break;

        col = col / 26 - 1;///计数0开始
    }
    name += QString::number(row);
    return name;
}

XlsxWriter::XlsxWriter()
{
}

XlsxWriter::~XlsxWriter()
{
    if (m_file.isOpen())
    {
        flushBuffer();
        m_file.close();
    }
}

bool XlsxWriter::open(const QString &path, QString *error)
{
    m_file.setFileName(path);
    if (!m_file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        if (error)
            *error = QObject::tr("无法写入 %1").arg(path);
        return false;
    }

    const QDateTime now = QDateTime::currentDateTime();
    const QDate date = now.date();
    const QTime time = now.time();
    m_dosDate = quint16(((date.year() - 1980) << 9) | (date.month() << 5) | date.day());
    m_dosTime = quint16((time.hour() << 11) | (time.minute() << 5) | (time.second() / 2));

    m_buffer.clear();
    m_buffer.reserve(kFlushThreshold * 2);
    return true;
}

bool XlsxWriter::flushBuffer()
{
    if (m_buffer.isEmpty())
        return true;
    if (m_failed)
    {
        m_buffer.clear();
        return false;
    }

    if (m_file.write(m_buffer) != m_buffer.size())
    {
        m_failed = true;
        m_buffer.clear();
        return false;
    }
    m_buffer.clear();
    return true;
}

bool XlsxWriter::beginEntry(const QByteArray &name)
{
    if (m_failed)
        return false;

    m_current = Entry();
    m_current.name = name;
    m_current.offset = quint32(m_file.pos() + m_buffer.size());
    m_crc = 0xFFFFFFFFu;
    m_size = 0;
    m_entryOpen = true;

    QByteArray header;
    putU32(header, 0x04034b50);
    putU16(header, 20);              // version needed
    putU16(header, 0x0008);          // flag: 使用 data descriptor
    putU16(header, 0);               // method: store
    putU16(header, m_dosTime);
    putU16(header, m_dosDate);
    putU32(header, 0);               // crc 稍后写入 descriptor
    putU32(header, 0);               // compressed size
    putU32(header, 0);               // uncompressed size
    putU16(header, quint16(name.size()));
    putU16(header, 0);               // extra length
    header += name;

    m_buffer += header;
    return m_buffer.size() < kFlushThreshold || flushBuffer();
}

bool XlsxWriter::writeBytes(const QByteArray &data)
{
    if (m_failed)
        return false;

    m_crc = crc32Update(m_crc, data.constData(), data.size());
    m_size += quint32(data.size());
    m_buffer += data;

    if (m_buffer.size() >= kFlushThreshold)
        return flushBuffer();
    return true;
}

bool XlsxWriter::endEntry()
{
    if (!m_entryOpen)
        return true;

    if (!flushBuffer())
        return false;

    const quint32 crc = m_crc ^ 0xFFFFFFFFu;

    QByteArray descriptor;
    putU32(descriptor, 0x08074b50);  // data descriptor 签名
    putU32(descriptor, crc);
    putU32(descriptor, m_size);
    putU32(descriptor, m_size);
    m_buffer += descriptor;

    m_current.crc = crc;
    m_current.size = m_size;
    m_entries.append(m_current);

    m_entryOpen = false;
    return flushBuffer();
}

bool XlsxWriter::addSheet(const QString &name)
{
    if (m_failed || !m_file.isOpen())
        return false;

    // 结束上一张工作表
    if (m_entryOpen && !endEntry())
        return false;

    QString sheetName = name;
    for (int i = 0; i < sheetName.size(); ++i)
    {
        const QChar c = sheetName.at(i);
        if (QString("\\/?*[]:").contains(c))
            sheetName[i] = QLatin1Char('_');
    }
    if (sheetName.isEmpty())
        sheetName = QString("Sheet%1").arg(m_sheetNames.size() + 1);
    if (sheetName.size() > 31)
        sheetName.truncate(31);
    m_sheetNames.append(sheetName);
    m_rowCount = 0;

    const QByteArray part = "xl/worksheets/sheet"
                            + QByteArray::number(m_sheetNames.size()) + ".xml";
    if (!beginEntry(part))
        return false;

    return writeBytes("<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
                      "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">\r\n"
                      "<sheetData>\r\n");
}

bool XlsxWriter::appendRow(int sheetIndex, const QVariantList &cells)
{
    // 流式写入, 只接受当前工作表
    if (sheetIndex < 0 || sheetIndex != m_sheetNames.size() - 1)
        return false;

    QByteArray rowXml;
    rowXml.reserve(cells.size() * 48);

    const int rowIndex = m_rowCount + 1;
    rowXml += "<row r=\"" + QByteArray::number(rowIndex) + "\">\r\n";

    for (int c = 0; c < cells.size(); ++c)
    {
        const QVariant &v = cells.at(c);
        switch (v.type())
        {
        case QVariant::Double:
        case QVariant::Int:
        case QVariant::UInt:
        case QVariant::LongLong:
        case QVariant::ULongLong:
            rowXml += "<c r=\"" + cellName(rowIndex, c) + "\"><v>"
                      + QByteArray::number(v.toDouble(), 'g', 15) + "</v></c>\r\n";
            break;
        default:
            rowXml += "<c r=\"" + cellName(rowIndex, c) + "\" t=\"inlineStr\"><is><t xml:space=\"preserve\">"
                      + xmlEscaped(v.toString()).toUtf8() + "</t></is></c>\r\n";
            break;
        }
    }
    rowXml += "</row>\r\n";

    if (!writeBytes(rowXml))
        return false;

    ++m_rowCount;
    return true;
}

bool XlsxWriter::writeMetaParts()
{
    const QStringList names = m_sheetNames;

    QByteArray contentTypes =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
        "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">\r\n"
        "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>\r\n"
        "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
        "<Override PartName=\"/xl/workbook.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/>\r\n"
        "<Override PartName=\"/xl/styles.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\"/>\r\n";
    for (int i = 0; i < names.size(); ++i)
        contentTypes += "<Override PartName=\"/xl/worksheets/sheet" + QByteArray::number(i + 1)
                        + ".xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/>\r\n";
    contentTypes += "</Types>\r\n";

    if (!beginEntry("[Content_Types].xml") || !writeBytes(contentTypes) || !endEntry())
        return false;

    const QByteArray rootRels =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">\r\n"
        "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"xl/workbook.xml\"/>\r\n"
        "</Relationships>\r\n";
    if (!beginEntry("_rels/.rels") || !writeBytes(rootRels) || !endEntry())
        return false;

    QByteArray workbook =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
        "<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" "
        "xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\"><sheets>\r\n";
    for (int i = 0; i < names.size(); ++i)
        workbook += "<sheet name=\"" + xmlEscaped(names.at(i)).toUtf8()
                    + "\" sheetId=\"" + QByteArray::number(i + 1)
                    + "\" r:id=\"rId" + QByteArray::number(i + 1) + "\"/>\r\n";
    workbook += "</sheets></workbook>\r\n";
    if (!beginEntry("xl/workbook.xml") || !writeBytes(workbook) || !endEntry())
        return false;

    QByteArray workbookRels =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">\r\n";
    for (int i = 0; i < names.size(); ++i)
        workbookRels += "<Relationship Id=\"rId" + QByteArray::number(i + 1)
                        + "\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\" Target=\"worksheets/sheet"
                        + QByteArray::number(i + 1) + ".xml\"/>\r\n";
    workbookRels += "<Relationship Id=\"rId" + QByteArray::number(names.size() + 1)
                    + "\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" Target=\"styles.xml\"/>\r\n"
                      "</Relationships>\r\n";
    if (!beginEntry("xl/_rels/workbook.xml.rels") || !writeBytes(workbookRels) || !endEntry())
        return false;

    const QByteArray styles =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\r\n"
        "<styleSheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">\r\n"
        "<fonts count=\"1\"><font><sz val=\"11\"/><name val=\"Calibri\"/></font></fonts>\r\n"
        "<fills count=\"1\"><fill><patternFill patternType=\"none\"/></fill></fills>\r\n"
        "<borders count=\"1\"><border/></borders>\r\n"
        "<cellStyleXfs count=\"1\"><xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\"/></cellStyleXfs>\r\n"
        "<cellXfs count=\"1\"><xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\" xfId=\"0\"/></cellXfs>\r\n"
        "</styleSheet>\r\n";
    if (!beginEntry("xl/styles.xml") || !writeBytes(styles) || !endEntry())
        return false;

    return true;
}

bool XlsxWriter::close(QString *error)
{
    if (!m_file.isOpen())
    {
        if (error)
            *error = QObject::tr("文件未打开");
        return false;
    }

    bool ok = !m_failed;

    // 结束最后一张工作表
    if (ok && m_entryOpen)
        ok = endEntry();

    // 工作表全部写完后, 再补 xlsx 的元数据(顺序不影响 zip 合法性)
    if (ok)
        ok = writeMetaParts();

    if (ok)
        ok = flushBuffer();

    if (ok)
    {
        // 中央目录
        const quint32 centralStart = quint32(m_file.pos());
        QByteArray central;

        for (int i = 0; i < m_entries.size(); ++i)
        {
            const Entry &e = m_entries.at(i);
            putU32(central, 0x02014b50);
            putU16(central, 20);
            putU16(central, 20);
            putU16(central, 0x0008);
            putU16(central, 0);
            putU16(central, m_dosTime);
            putU16(central, m_dosDate);
            putU32(central, e.crc);
            putU32(central, e.size);
            putU32(central, e.size);
            putU16(central, quint16(e.name.size()));
            putU16(central, 0);        // extra
            putU16(central, 0);        // comment
            putU16(central, 0);        // disk number
            putU16(central, 0);        // internal attr
            putU32(central, 0);        // external attr
            putU32(central, e.offset);
            central += e.name;
        }

        const quint32 centralSize = quint32(central.size());

        putU32(central, 0x06054b50);
        putU16(central, 0);
        putU16(central, 0);
        putU16(central, quint16(m_entries.size()));
        putU16(central, quint16(m_entries.size()));
        putU32(central, centralSize);
        putU32(central, centralStart);
        putU16(central, 0);

        ok = (m_file.write(central) == central.size());
    }

    m_file.close();

    if (!ok && error)
        *error = QObject::tr("写入 xlsx 失败: %1").arg(m_file.fileName());
    return ok;
}
