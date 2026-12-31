#include "XlsxWriter.h"
#include <QDateTime>
#include <QDir>
#include <QTemporaryFile>

#pragma execution_character_set("utf-8")

namespace {

const int kFlushThreshold = 256 * 1024;   // 写缓冲阈值
const int kCopyChunk      = 1024 * 1024;  // 临时文件拷进 zip 的块大小

const char kSheetHeaderXml[] =
    "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
    "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">\n"
    "<sheetData>\n";

const char kSheetFooterXml[] = "</sheetData>\n</worksheet>\n";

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

// crc 以 0xFFFFFFFF 为初值, 结束后再取反
quint32 crc32Update(quint32 crc, const char *data, int size)
{
    for (int i = 0; i < size; ++i)
        crc = crcTableEntry((crc ^ quint8(data[i])) & 0xFF) ^ (crc >> 8);
    return crc;
}

quint32 crc32Of(const QByteArray &data)
{
    return crc32Update(0xFFFFFFFFu, data.constData(), data.size()) ^ 0xFFFFFFFFu;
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

QByteArray xmlEscaped(const QString &text)
{
    QByteArray out;
    out.reserve(text.toUtf8().size());
    for (int i = 0; i < text.size() && out.size() < 32000; ++i)
    {
        const auto c = text.at(i).unicode();
        switch (c)
        {
        case '&':  out += "&amp;";  break;
        case '<':  out += "&lt;";   break;
        case '>':  out += "&gt;";   break;
        case '"':  out += "&quot;"; break;
        default:
            if (c < 0x20 && c != '\t' && c != '\n' && c != '\r')/// 控制字符会让 Excel 报文件损坏
                break;
            else if (c < 0x80)
                out.append((char)c);
            else
                out += QString(c).toUtf8();
            break;
        }
    }
    return out;
}

QByteArray cellName(uint32_t row, uint32_t col)
{
    QByteArray name;
    for (;;)
    {
        name.prepend('A' + col % 26);
        if (col < 26)
            break;

        col = col / 26 - 1;///计数0开始
    }
    name += QByteArray::number(row);
    return name;
}

QString sanitizeSheetName(const QString &name, int index)
{
    QString sheetName = name;
    for (int i = 0; i < sheetName.size(); ++i)
    {
        if (QString("\\/?*[]:").contains(sheetName.at(i)))
            sheetName[i] = QLatin1Char('_');
    }
    if (sheetName.isEmpty())
        sheetName = QString("Sheet%1").arg(index + 1);
    if (sheetName.size() > 31)
        sheetName.truncate(31);
    return sheetName;
}

} // namespace

XlsxWriter::XlsxWriter()
{
}

XlsxWriter::~XlsxWriter()
{
    releaseSheets();
    if (m_file.isOpen())
        m_file.close();
}

void XlsxWriter::releaseSheets()
{
    for (int i = 0; i < m_sheets.size(); ++i)
    {
        if (m_sheets[i].file)
        {
            m_sheets[i].file->close();
            delete m_sheets[i].file;
            m_sheets[i].file = nullptr;
        }
    }
}

bool XlsxWriter::open(const QString &path, const QStringList &sheetNames, QString *error)
{
    if (sheetNames.isEmpty())
    {
        if (error)
            *error = QObject::tr("没有工作表");
        return false;
    }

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

    for (int i = 0; i < sheetNames.size(); ++i)
    {
        Sheet sheet;
        sheet.name = sanitizeSheetName(sheetNames.at(i), i);
        sheet.crc = 0xFFFFFFFFu;
        sheet.file = new QTemporaryFile(QDir::tempPath() + "/vgxlsx-XXXXXX.xml");
        if (!sheet.file->open())
        {
            if (error)
                *error = QObject::tr("无法创建临时文件");
            delete sheet.file;
            m_sheets.append(sheet);
            releaseSheets();
            m_file.close();
            return false;
        }
        m_sheets.append(sheet);
    }

    return true;
}

bool XlsxWriter::flushBuffer()
{
    if (m_buffer.isEmpty())
        return true;

    if (m_failed || m_currentSheet < 0 || !m_sheets[m_currentSheet].file)
    {
        m_buffer.clear();
        m_failed = true;
        return false;
    }

    Sheet &sheet = m_sheets[m_currentSheet];
    if (sheet.file->write(m_buffer) != m_buffer.size())
    {
        m_failed = true;
        m_buffer.clear();
        return false;
    }

    sheet.crc = crc32Update(sheet.crc, m_buffer.constData(), m_buffer.size());
    sheet.size += quint32(m_buffer.size());
    m_buffer.clear();
    return true;
}

bool XlsxWriter::finishSheet()
{
    if (m_currentSheet < 0)
        return true;

    Sheet &sheet = m_sheets[m_currentSheet];
    if (sheet.rows == 0)
        m_buffer += kSheetHeaderXml;      // 空表也要有完整的 XML
    m_buffer += kSheetFooterXml;

    if (!flushBuffer())
        return false;

    sheet.file->flush();
    sheet.crc ^= 0xFFFFFFFFu;             // 收尾
    m_currentSheet = -1;
    return true;
}

bool XlsxWriter::startSheet()
{
    if (m_failed || !m_file.isOpen() || m_nextSheet>0 || m_sheets.isEmpty())
        return false;

    m_currentSheet = 0;
    m_nextSheet=1;
    return true;
}

bool XlsxWriter::nextSheet()
{
    if (m_failed || !m_file.isOpen())
        return false;

    if (!finishSheet())
        return false;

    if (m_nextSheet >= m_sheets.size())
        return false;

    // 名字以 open() 传入的为准, 这里只按顺序推进
    m_currentSheet = m_nextSheet;
    ++m_nextSheet;
    return true;
}

bool XlsxWriter::appendRow(const QVariantList &cells)
{
    if (m_failed || m_currentSheet < 0)
        return false;

    Sheet &sheet = m_sheets[m_currentSheet];
    const int rowIndex = sheet.rows + 1;

    if (sheet.rows == 0)
        m_buffer += kSheetHeaderXml;

    QByteArray rowXml;
    rowXml.reserve(cells.size() * 48);
    rowXml += "<row r=\"" + QByteArray::number(rowIndex) + "\">\n";

    for (int c = 0; c < cells.size(); ++c)
    {
        const QVariant &v = cells.at(c);
        const QByteArray ref = cellName(rowIndex, c);
        switch (v.type())
        {
        case QVariant::Double:
        case QMetaType::Float:
            rowXml += "<c r=\"" + ref + "\"><v>"
                + QByteArray::number(v.toDouble(), 'g', 15) + "</v></c>\n";
            break;
        case QMetaType::Short:
        case QVariant::Int:
        case QVariant::LongLong:
            rowXml += "<c r=\"" + ref + "\"><v>"
                + QByteArray::number(v.toLongLong()) + "</v></c>\n";
            break;
        case QMetaType::UShort:
        case QVariant::UInt:
        case QVariant::ULongLong:
            rowXml += "<c r=\"" + ref + "\"><v>"
                      + QByteArray::number(v.toULongLong()) + "</v></c>\n";
            break;
        case QVariant::DateTime:
            rowXml += "<c r=\"" + ref + "\" t=\"inlineStr\"><is><t xml:space=\"preserve\">"
                      + v.toDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz").toUtf8() + "</t></is></c>\n";
            break;
        default:
            rowXml += "<c r=\"" + ref + "\" t=\"inlineStr\"><is><t xml:space=\"preserve\">"
                      + xmlEscaped(v.toString()) + "</t></is></c>\n";
            break;
        }
    }
    rowXml += "</row>\n";

    m_buffer += rowXml;
    ++sheet.rows;

    if (m_buffer.size() >= kFlushThreshold)
        return flushBuffer();
    return true;
}

// 写一个内容在内存里的小条目
bool XlsxWriter::writeEntry(const QByteArray &name, const QByteArray &data)
{
    if (m_failed)
        return false;

    Entry entry;
    entry.name = name;
    entry.offset = quint32(m_file.pos());
    entry.crc = crc32Of(data);
    entry.size = quint32(data.size());

    QByteArray header;
    putU32(header, 0x04034b50);
    putU16(header, 20);              // version needed
    putU16(header, 0);               // flags: 普通条目(无 data descriptor)
    putU16(header, 0);               // method: store
    putU16(header, m_dosTime);
    putU16(header, m_dosDate);
    putU32(header, entry.crc);
    putU32(header, entry.size);
    putU32(header, entry.size);
    putU16(header, quint16(name.size()));
    putU16(header, 0);               // extra length
    header += name;

    if (m_file.write(header) != header.size()
        || (data.size() > 0 && m_file.write(data) != data.size()))
    {
        m_failed = true;
        return false;
    }

    m_entries.append(entry);
    return true;
}

// 从临时文件流式拷一个条目(crc/大小已算出)
bool XlsxWriter::writeEntryFromFile(const QByteArray &name, QTemporaryFile *file,
                                    quint32 crc, quint32 size)
{
    if (m_failed || !file)
        return false;

    if (!file->seek(0))
    {
        m_failed = true;
        return false;
    }

    Entry entry;
    entry.name = name;
    entry.offset = quint32(m_file.pos());
    entry.crc = crc;
    entry.size = size;

    QByteArray header;
    putU32(header, 0x04034b50);
    putU16(header, 20);
    putU16(header, 0);
    putU16(header, 0);
    putU16(header, m_dosTime);
    putU16(header, m_dosDate);
    putU32(header, crc);
    putU32(header, size);
    putU32(header, size);
    putU16(header, quint16(name.size()));
    putU16(header, 0);
    header += name;

    if (m_file.write(header) != header.size())
    {
        m_failed = true;
        return false;
    }

    quint32 copied = 0;
    while (true)
    {
        const QByteArray chunk = file->read(kCopyChunk);
        if (chunk.isEmpty())
            break;
        if (m_file.write(chunk) != chunk.size())
        {
            m_failed = true;
            return false;
        }
        copied += quint32(chunk.size());
    }

    if (copied != size)
    {
        m_failed = true;
        return false;
    }

    m_entries.append(entry);
    return true;
}

bool XlsxWriter::writeMetaParts()
{
    // ---- [Content_Types].xml, OPC 要求它必须是包内第一个 part ----
    QByteArray contentTypes =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
        "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
        "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
        "<Override PartName=\"/xl/workbook.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/>"
        "<Override PartName=\"/xl/styles.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\"/>";
    for (int i = 0; i < m_sheets.size(); ++i)
        contentTypes += "<Override PartName=\"/xl/worksheets/sheet" + QByteArray::number(i + 1)
                        + ".xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/>";
    contentTypes += "</Types>";
    if (!writeEntry("[Content_Types].xml", contentTypes))
        return false;

    const QByteArray rootRels =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
        "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"xl/workbook.xml\"/>"
        "</Relationships>";
    if (!writeEntry("_rels/.rels", rootRels))
        return false;

    QByteArray workbook =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" "
        "xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\"><sheets>";
    for (int i = 0; i < m_sheets.size(); ++i)
        workbook += "<sheet name=\"" + xmlEscaped(m_sheets.at(i).name)
                    + "\" sheetId=\"" + QByteArray::number(i + 1)
                    + "\" r:id=\"rId" + QByteArray::number(i + 1) + "\"/>";
    workbook += "</sheets></workbook>";
    if (!writeEntry("xl/workbook.xml", workbook))
        return false;

    QByteArray workbookRels =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">\n";
    for (int i = 0; i < m_sheets.size(); ++i)
        workbookRels += "<Relationship Id=\"rId" + QByteArray::number(i + 1)
                        + "\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\" Target=\"worksheets/sheet"
                        + QByteArray::number(i + 1) + ".xml\"/>\n";
    workbookRels += "<Relationship Id=\"rId" + QByteArray::number(m_sheets.size() + 1)
                    + "\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" Target=\"styles.xml\"/>"
                      "</Relationships>";
    if (!writeEntry("xl/_rels/workbook.xml.rels", workbookRels))
        return false;

    const QByteArray styles =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<styleSheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">\n"
        "<fonts count=\"1\"><font><sz val=\"11\"/><name val=\"Calibri\"/></font></fonts>\n"
        "<fills count=\"1\"><fill><patternFill patternType=\"none\"/></fill></fills>\n"
        "<borders count=\"1\"><border/></borders>"
        "<cellStyleXfs count=\"1\"><xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\"/></cellStyleXfs>\n"
        "<cellXfs count=\"1\"><xf numFmtId=\"0\" fontId=\"0\" fillId=\"0\" borderId=\"0\" xfId=\"0\"/></cellXfs>\n"
        "</styleSheet>";
    if (!writeEntry("xl/styles.xml", styles))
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

    bool ok = !m_failed && finishSheet();

    if (ok)
        ok = writeMetaParts();

    // 各工作表([Content_Types].xml 已经在包首)
    for (int i = 0; ok && i < m_sheets.size(); ++i)
    {
        const QByteArray part = "xl/worksheets/sheet" + QByteArray::number(i + 1) + ".xml";
        ok = writeEntryFromFile(part, m_sheets[i].file, m_sheets[i].crc, m_sheets[i].size);
    }

    if (ok)
    {
        const quint32 centralStart = quint32(m_file.pos());
        QByteArray central;

        for (int i = 0; i < m_entries.size(); ++i)
        {
            const Entry &e = m_entries.at(i);
            putU32(central, 0x02014b50);
            putU16(central, 20);       // version made by
            putU16(central, 20);       // version needed
            putU16(central, 0);        // flags
            putU16(central, 0);        // method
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
    releaseSheets();

    if (!ok && error)
        *error = QObject::tr("写入 xlsx 失败");
    return ok;
}
