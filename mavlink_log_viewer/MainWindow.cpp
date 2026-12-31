#include "MainWindow.h"
#include "XlsxWriter.h"
#include "XmtSchema.h"
#include <QAction>
#include <QApplication>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QHeaderView>
#include <QLabel>
#include <QMap>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QUdpSocket>
#include <QNetworkProxy>
#include <QTimer>
#include <QCheckbox>
#include <QPushButton>
#include <QProgressBar>

#include <QtEndian>

#include "ui_MainWindow.h"

#pragma execution_character_set("utf-8")

// 允许 STX 不在记录边界: 找到下一个有效 MAVLink 帧起点
static int findFrameStart(const uint8_t *data, int size, int from)
{
    for (int i = from; i < size - 2; ++i) {
        uint8_t stx = data[i];
        uint8_t len = data[i + 1];
        if (stx == MAVLINK_STX_MAVLINK1 && len <= 255) {
            if (i + 6 + len + 2 <= size) return i;
        } else if (stx == MAVLINK_STX && len <= 255) {
            if (i + 10 + len + 2 <= size) {
                uint8_t incompat = data[i + 2];
                uint16_t frame_len = 10 + len + 2 + ((incompat & 0x01) ? 13 : 0);
                if (i + frame_len <= size) return i;
            }
        }
    }
    return -1;
}
//==========================================================================
// 按 xmt.xml 导出 xlsx(每个消息一个文件: 字段定义表 + 换算后的数据表)
//==========================================================================
static QString xmtXmlPath()
{
    const QString beside = QCoreApplication::applicationDirPath() + "/xmt.xml";
    if (QFile::exists(beside))
        return beside;
#ifdef VG_XMT_XML_PATH
    const QString fromSource = QString::fromUtf8(VG_XMT_XML_PATH);
    if (QFile::exists(fromSource))
        return fromSource;
#endif
    return beside;
}

static QString safeFileName(const QString &name)
{
    QString out = name;
    for (int i = 0; i < out.size(); ++i) {
        if (QString("\\/:*?\"<>|").contains(out.at(i)))
            out[i] = QLatin1Char('_');
    }
    return out;
}

static const mavlink_field_info_t *findFieldInfo(const mavlink_message_info_t *info, const QString &name)
{
    if (!info)
        return nullptr;
    const QByteArray utf8 = name.toUtf8();
    for (unsigned int i = 0; i < info->num_fields; ++i) {
        if (qstrcmp(info->fields[i].name, utf8.constData()) == 0)
            return &info->fields[i];
    }
    return nullptr;
}

// 取标量字段的原始数值(数组/字符串返回 false)
static bool fieldRawNumber(const mavlink_field_info_t &finfo, const mavlink_message_t &msg, QVariant *out)
{
    if (finfo.array_length != 0)
        return false;

    const char *p = (const char *)_MAV_PAYLOAD(&msg) + finfo.wire_offset;
    switch (finfo.type) {
    case MAVLINK_TYPE_UINT8_T:  *out = *(const quint8 *)p;  return true;
    case MAVLINK_TYPE_INT8_T:   *out = *(const qint8 *)p;   return true;
    case MAVLINK_TYPE_UINT16_T: *out = qFromLittleEndian<quint16>(p); return true;
    case MAVLINK_TYPE_INT16_T:  *out = qFromLittleEndian<qint16>(p);  return true;
    case MAVLINK_TYPE_UINT32_T: *out = qFromLittleEndian<quint32>(p); return true;
    case MAVLINK_TYPE_INT32_T:  *out = qFromLittleEndian<qint32>(p);  return true;
    case MAVLINK_TYPE_UINT64_T: *out = double(qFromLittleEndian<quint64>(p)); return true;
    case MAVLINK_TYPE_INT64_T:  *out = double(qFromLittleEndian<qint64>(p));  return true;
    case MAVLINK_TYPE_FLOAT:    *out = double(qFromLittleEndian<float>(p));   return true;
    case MAVLINK_TYPE_DOUBLE:   *out = qFromLittleEndian<double>(p);          return true;                
    }
    return false;
}

// 计算完整 MAVLink 帧字节数(从 STX 算起, 不含时间戳)
static uint16_t calcFrameLen(const uint8_t *frame, int available)
{
    if (available < 2) return 0;
    uint8_t stx = frame[0];
    uint8_t len = frame[1];
    if (stx == MAVLINK_STX_MAVLINK1) {
        return 6 + len + 2;
    }
    if (stx == MAVLINK_STX && available >= 10) {
        uint8_t incompat = frame[2];
        uint16_t base = 10 + len + 2;
        if (incompat & 0x01) base += 13;
        return base;
    }
    return 0;
}

// 通用地从 mavlink_message_t 里按反射取字段值
static QString fieldValueAsString(const mavlink_field_info_t &finfo,
                                  const mavlink_message_t &msg,
                                  const XmtField *f)
{
    const char *payload = (const char *)_MAV_PAYLOAD(&msg);
    const char *p = payload + finfo.wire_offset;

    bool is_array = (finfo.array_length != 0);
    QStringList values;

    for (unsigned int i = 0; i < (is_array ? finfo.array_length : 1); ++i) {
        QString val;
        switch (finfo.type) {
        case MAVLINK_TYPE_CHAR:
            val = QString::fromLatin1(reinterpret_cast<const char *>(p),
                                      is_array ? finfo.array_length : 1);
            if (!is_array) break;
            {
                int nul = val.indexOf(QChar(0));
                if (nul >= 0) val.truncate(nul);
            }
            return val;

        case MAVLINK_TYPE_UINT8_T:  val = f ? QString::number(f->scale()*(quint8)p[i] + (f->hasOffset ? f->offset : 0.0))
            : QString::number((quint8)p[i]); break;
        case MAVLINK_TYPE_INT8_T:   val = f ? QString::number(f->scale()*(qint8)p[i] + (f->hasOffset ? f->offset : 0.0))
            : QString::number((qint8)p[i]); break;
        case MAVLINK_TYPE_UINT16_T: val = f ?QString::number(f->scale()*qFromLittleEndian<quint16>(p + i * 2) + (f->hasOffset ? f->offset : 0.0))
            : QString::number(qFromLittleEndian<quint16>(p + i * 2)); break;
        case MAVLINK_TYPE_INT16_T:  val = f ? QString::number(f->scale()*qFromLittleEndian<qint16>(p + i * 2) + (f->hasOffset ? f->offset : 0.0))
            : QString::number(qFromLittleEndian<qint16>(p + i * 2)); break;
        case MAVLINK_TYPE_UINT32_T: val = f ? QString::number(f->scale()*qFromLittleEndian<quint32>(p + i * 4) + (f->hasOffset ? f->offset : 0.0))
            : QString::number(qFromLittleEndian<quint32>(p + i * 4)); break;
        case MAVLINK_TYPE_INT32_T:  val = f ? QString::number(f->scale()*qFromLittleEndian<quint32>(p + i * 4) + (f->hasOffset ? f->offset : 0.0), 'f', 8)
            : val = QString::number(qFromLittleEndian<quint32>(p + i * 4)); break;
        case MAVLINK_TYPE_UINT64_T: val = f ? QString::number(f->scale()*qFromLittleEndian<quint64>(p + i * 8) + (f->hasOffset ? f->offset : 0.0), 'f', 8)
            : QString::number(qFromLittleEndian<quint64>(p + i * 8)); break;
        case MAVLINK_TYPE_INT64_T:  val = f ? QString::number(f->scale()*qFromLittleEndian<qint64>(p + i * 8) + (f->hasOffset ? f->offset : 0.0))
            : QString::number(qFromLittleEndian<qint64>(p + i * 8)); break;
        case MAVLINK_TYPE_FLOAT:    val = f ? QString::number(f->scale()*qFromLittleEndian<float>(p + i * 4) + (f->hasOffset ? f->offset : 0.0), 'g', 8)
            : QString::number(qFromLittleEndian<float>(p + i * 4), 'g', 8); break;
        case MAVLINK_TYPE_DOUBLE:   val = f ? QString::number(f->scale()*qFromLittleEndian<double>(p + i * 8) + (f->hasOffset ? f->offset : 0.0), 'g', 12)
            : QString::number(qFromLittleEndian<double>(p + i * 8), 'g', 12); break;
        default: val = "?";
        }
        values.append(val);
    }
    return values.join(", ");
}

static QString fieldTypeToString(unsigned int t, unsigned int array_len)
{
    static const char *names[] = {
        "char", "uint8", "int8", "uint16", "int16",
        "uint32", "int32", "uint64", "int64",
        "float", "double"
    };
    QString s = (t <= MAVLINK_TYPE_DOUBLE) ? names[t] : "unknown";
    if (array_len > 1)
        s += QString("[%1]").arg(array_len);
    return s;
}

//==========================================================================
// MainWindow
//==========================================================================
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
, ui(new Ui::MainWindow)
, m_udp(nullptr), m_curTm(0), m_curSnd(0), m_xmtSchema(new XmtSchema)
{
    ui->setupUi(this);
    _initUi();

    QString error;
    if (!m_xmtSchema->load(xmtXmlPath(), &error)) {
        QMessageBox::warning(this, tr("导出失败"),
            tr("读取 xmt.xml 失败: %1\n路径: %2").arg(error, xmtXmlPath()));
    }
}

MainWindow::~MainWindow()
{
    delete ui;
    delete m_xmtSchema;
}

void MainWindow::onOpenFile()
{
    QString path = QFileDialog::getOpenFileName(
        this, tr("打开 MAVLink 日志"), QString(),
        tr("MAVLink 日志 (*.mavlink);;所有文件 (*)"));
    if (path.isEmpty()) return;

    QApplication::setOverrideCursor(Qt::WaitCursor);
    bool ok = parseLog(path);
    QApplication::restoreOverrideCursor();

    if (!ok) {
        QMessageBox::warning(this, tr("打开失败"), tr("无法打开或解析该文件"));
        return;
    }

    m_tip->setText(tr("文件: %1  (共 %2 条记录)")
                         .arg(QFileInfo(path).fileName()).arg(m_allRecords.size()));

    // 汇总按 msgid 计数
    QMap<uint32_t, int> counts;
    for (int i = 0; i < m_allRecords.size(); ++i)
        counts[m_allRecords.at(i).msg.msgid]++;

    // 填左侧 msg ID 列表
    ui->msgIdTable->setSortingEnabled(false);
    ui->msgIdTable->setRowCount(counts.size() + 1);   // +1 "全部" 行
    int row = 0;
    ui->msgIdTable->setItem(row, 0, new QTableWidgetItem(tr("(全部)")));
    ui->msgIdTable->setItem(row, 1, new QTableWidgetItem(tr("—")));
    ui->msgIdTable->setItem(row, 2, new QTableWidgetItem(QString::number(m_allRecords.size())));
    ++row;
    for (auto it = counts.begin(); it != counts.end(); ++it) {
        ui->msgIdTable->setItem(row, 0, new QTableWidgetItem(QString::number(it.key())));
        ui->msgIdTable->setItem(row, 1, new QTableWidgetItem(msgName(it.key())));
        ui->msgIdTable->setItem(row, 2, new QTableWidgetItem(QString::number(it.value())));
        ++row;
    }
    ui->msgIdTable->setSortingEnabled(true);
    ui->msgIdTable->selectRow(0);

    onMsgIdSelectionChanged();
    if (m_bSend)
        _sendUdp();
}

bool MainWindow::parseLog(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return false;

    QDataStream strm;
    strm.setDevice(&file);

    int size = file.bytesAvailable();
    m_allRecords.clear();

    const int channel = 0;

    int offset = 0;
    while (size - offset > 8) {
        mavlink_reset_channel_status(channel);
        qint64 ts;
        strm >> ts;
        offset += 8;

        mavlink_message_t msg;
        mavlink_status_t st;
        while (size>offset++)
        {
            uint8_t c;
            strm >> c;
            if (1 == mavlink_parse_char(channel, c, &msg, &st))
            {
                LogRecord rec;
                rec.timestampUsec = ts;
                rec.msg = msg;
                m_allRecords.append(rec);
                break;
            }
        }
    }
    m_curSnd = 0;
    m_curTm = 0;
    ui->progressBar->setMaximum(m_allRecords.size());

    return true;
}

void MainWindow::onMsgIdSelectionChanged()
{
    int row = ui->msgIdTable->currentRow();
    if (row < 0 || row >= ui->msgIdTable->rowCount()) row = 0;

    uint32_t selectedMsgId = 0xFFFFFFFF;
    if (row > 0) {
        QTableWidgetItem *item = ui->msgIdTable->item(row, 0);
        selectedMsgId = item->text().toUInt();
    }

    m_filteredIndices.clear();
    for (int i = 0; i < m_allRecords.size(); ++i) {
        if (row == 0 || m_allRecords.at(i).msg.msgid == selectedMsgId)
            m_filteredIndices.append(i);
    }

    // 填中间记录列表

    ui->recordTable->setTextElideMode(Qt::ElideLeft);
    ui->recordTable->setSortingEnabled(false);
    ui->recordTable->setRowCount(m_filteredIndices.size());
    for (int r = 0; r < m_filteredIndices.size(); ++r) {
        const LogRecord &rec = m_allRecords.at(m_filteredIndices.at(r));
        auto item = new QTableWidgetItem(formatTimestamp(rec.timestampUsec));
        ui->recordTable->setItem(r, 0, item);
        ui->recordTable->setItem(r, 1,
            new QTableWidgetItem(QString::number(rec.msg.msgid)));
        ui->recordTable->setItem(r, 2,
            new QTableWidgetItem(msgName(rec.msg.msgid)));
        ui->recordTable->setItem(r, 3,
            new QTableWidgetItem(QString("%1/%2").arg(rec.msg.sysid).arg(rec.msg.compid)));
        ui->recordTable->setItem(r, 4,
            new QTableWidgetItem(QString::number(rec.msg.seq)));
    }
    ui->recordTable->setSortingEnabled(true);

    ui->fieldTable->setRowCount(0);
    if (!m_filteredIndices.isEmpty()) ui->recordTable->selectRow(0);
}

void MainWindow::onRecordSelectionChanged()
{
    int row = ui->recordTable->currentRow();
    if (row < 0 || row >= m_filteredIndices.size()) {
        ui->fieldTable->setRowCount(0);
        return;
    }
    showRecordDetail(m_allRecords.at(m_filteredIndices.at(row)));
}

void MainWindow::showRecordDetail(const LogRecord &rec)
{
    const mavlink_message_info_t *info = mavlink_get_message_info(&rec.msg);

    QStringList headNames = {
        tr("帧版本"), tr("消息 ID"), tr("消息名"),
        tr("Sys ID"), tr("Comp ID"), tr("Seq"),
        tr("Payload 长度"), tr("v2 标志位 (incompat/compat)")
    };
    QStringList headVals;
    headVals << ((rec.msg.magic == MAVLINK_STX) ? "v2 (0xFD)" : "v1 (0xFE)");
    headVals << QString::number(rec.msg.msgid);
    headVals << (info ? QString::fromLatin1(info->name) : tr("(未知)"));
    headVals << QString::number(rec.msg.sysid);
    headVals << QString::number(rec.msg.compid);
    headVals << QString::number(rec.msg.seq);
    headVals << QString::number(rec.msg.len);
    if (rec.msg.magic == MAVLINK_STX) {
        headVals << QString("0x%1 / 0x%2").arg(rec.msg.incompat_flags, 2, 16, QChar('0'))
                                        .arg(rec.msg.compat_flags, 2, 16, QChar('0'));
    } else {
        headVals << QString::fromLatin1("-");
    }
    int row = 0;
    ui->fieldTable->setRowCount(headNames.size() + (info ? info->num_fields : 0));
    for (int i = 0; i < headNames.size(); ++i) {
        ui->fieldTable->setItem(row, 0, new QTableWidgetItem(headNames[i]));
        ui->fieldTable->setItem(row, 1, new QTableWidgetItem(tr("header")));
        ui->fieldTable->setItem(row, 2, new QTableWidgetItem(headVals[i]));
        ++row;
    }

    if (info) {
        auto xmtMsg = m_xmtSchema->findById(rec.msg.msgid);
        for (unsigned int i = 0; i < info->num_fields; ++i) {
            const mavlink_field_info_t &finfo = info->fields[i];
            ui->fieldTable->setItem(row, 0, new QTableWidgetItem(QString::fromLatin1(finfo.name)));
            ui->fieldTable->setItem(row, 1,
                new QTableWidgetItem(fieldTypeToString(finfo.type, finfo.array_length)));
            ui->fieldTable->setItem(row, 2,
                new QTableWidgetItem(fieldValueAsString(finfo, rec.msg, xmtMsg? xmtMsg->getFieldByName(finfo.name) : nullptr)));
            ++row;
        }
    }
}

void MainWindow::_sendUdp()
{
    if (!m_udp)
    {
        m_udp = new QUdpSocket(this);
        m_udp->setProxy(QNetworkProxy::NoProxy);
        if (!m_udp->bind(QHostAddress::LocalHost, 14551, QAbstractSocket::ReuseAddressHint | QUdpSocket::ShareAddress))
        {
            delete m_udp;
            m_udp = nullptr;
        }     
    }
    if (!m_udp || !m_bSend) return;

    for (int i = m_curSnd; i < m_allRecords.count(); ++i)
    {
        auto &itr = m_allRecords[i];
        if (m_curTm >= itr.timestampUsec || i==m_curSnd)
        {
            if (m_curTm < itr.timestampUsec)
                m_curTm = itr.timestampUsec;
            if (auto entry = mavlink_get_msg_entry(itr.msg.msgid))
            {
                auto msg = itr.msg;
                mavlink_finalize_message_target(&msg, 0xA5, 0x5A, entry->min_msg_len, entry->max_msg_len, entry->crc_extra, msg.target_sysid);
                uint8_t buff[256];
                auto len = mavlink_msg_to_send_buffer(buff, &msg);
                m_udp->writeDatagram((const char*)buff, len, QHostAddress::LocalHost, 14550);
            }
            ui->progressBar->setValue(i+1);
            continue;
        }
        auto ms = (itr.timestampUsec - m_curTm)/1000;
        ms = ms < 5 ? 5 : ms;
        QTimer::singleShot(ms, this, &MainWindow::_sendUdp);
        m_curTm += ms * 1000;
        m_curSnd = i;
        return;
    }
    m_curTm = 0;
}

void MainWindow::_initUi()
{
    m_tip = new QLabel(tr("请通过 文件 -> 打开 载入日志"));
    ui->statusBar->addWidget(m_tip);
    // 菜单动作
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::onOpenFile);
    connect(ui->actionExport, &QAction::triggered, this, &MainWindow::onExportXlsx);

    // 顶部 Udp 发送控制
    connect(ui->udpCheck, &QCheckBox::stateChanged, this, [this](int st) {
        if (st == Qt::Checked && !m_bSend)
        {
            m_bSend = true;
            m_curTm = 0;
            _sendUdp();
        }
        else if (st == Qt::Unchecked)
        {
            m_bSend = false;
        }
    });
    connect(ui->resetUdpButton, &QPushButton::clicked, this, [this] {
        m_curTm = 0;
        if (m_curSnd > 0)
            m_curSnd = 0;
        else if (!m_allRecords.isEmpty())
            _sendUdp();
    });

    // 三栏宽度分配
    ui->splitter->setStretchFactor(0, 2);
    ui->splitter->setStretchFactor(1, 4);
    ui->splitter->setStretchFactor(2, 3);
    ui->splitter->setSizes(QList<int>() << 220 << 520 << 400);

    ui->msgIdTable->setColumnWidth(0, 60);
    ui->msgIdTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->msgIdTable->setColumnWidth(2, 100);
    ui->msgIdTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);

    connect(ui->msgIdTable, &QTableWidget::itemSelectionChanged,
        this, &MainWindow::onMsgIdSelectionChanged);
    connect(ui->recordTable, &QTableWidget::itemSelectionChanged,
        this, &MainWindow::onRecordSelectionChanged);
}

QString MainWindow::formatTimestamp(quint64 usec) const
{
    return QDateTime::fromMSecsSinceEpoch(usec / 1000).toString("yyyy-MM-dd HH:mm:ss.zzz");
}

QString MainWindow::msgName(uint32_t msgid) const
{
    for (int i = 0; i < m_allRecords.size(); ++i) {
        if (m_allRecords.at(i).msg.msgid == msgid) {
            const mavlink_message_info_t *info = mavlink_get_message_info(&m_allRecords.at(i).msg);
            return info ? QString::fromLatin1(info->name) : QString::number(msgid);
        }
    }
    return QString::number(msgid);
}

void MainWindow::onExportXlsx()
{
    if (m_allRecords.isEmpty()) {
        QMessageBox::information(this, tr("导出"), tr("请先打开一个 .mavlink 日志文件"));
        return;
    }

    const QString dir = QFileDialog::getExistingDirectory(this, tr("选择导出目录"));
    if (dir.isEmpty())
        return;

    int fileCount = 0;
    int rowCount = 0;

    QStringList failures;
    QApplication::setOverrideCursor(Qt::WaitCursor);

    for (int mi = 0; mi < m_xmtSchema->messages().size(); ++mi) {
        const XmtMessage &xmsg = m_xmtSchema->messages().at(mi);

        QVector<const LogRecord *> recs;
        for (int i = 0; i < m_allRecords.size(); ++i) {
            if (int(m_allRecords.at(i).msg.msgid) == xmsg.id)
                recs.append(&m_allRecords.at(i));
        }

        const QString fileName = QDir(dir).filePath(safeFileName(xmsg.name) + ".xlsx");
        XlsxWriter writer;
        QString error;
        if (!writer.open(fileName, QStringList() << tr("字段定义") << tr("数据"), &error)) {
            failures << QString("%1: %2").arg(xmsg.name, error);
            continue;
        }

        // ---- 表1: 字段定义 ----
        writer.startSheet();
        writer.appendRow(QVariantList()
                            << tr("消息") << QString("%1 (%2)").arg(xmsg.name).arg(xmsg.id));
        writer.appendRow(QVariantList()
                            << tr("字段名") << tr("类型") << tr("单位") << tr("字节区间")
                            << tr("LSB 表达式") << tr("LSB") << tr("offset") << tr("说明"));
        for (int fi = 0; fi < xmsg.fields.size(); ++fi) {
            const XmtField &f = xmsg.fields.at(fi);
            writer.appendRow(QVariantList()
                                << f.name
                                << f.type
                                << f.units
                                << (f.byteBegin > 0 ? QString("%1~%2").arg(f.byteBegin).arg(f.byteEnd) : QString())
                                << f.lsbExpr
                                << (f.hasLsb ? QVariant(f.lsb) : QVariant(QString()))
                                << (f.hasOffset ? QVariant(f.offset) : QVariant(QString()))
                                << f.desc);
        }

        // ---- 表2: 数据(物理值 = raw * LSB + offset) ----
        writer.nextSheet();
        QVariantList header;
        header << tr("时间(UTC)");
        for (int fi = 0; fi < xmsg.fields.size(); ++fi) {
            const XmtField &f = xmsg.fields.at(fi);
            header << QString("%1 (%2)").arg(f.name, f.units.isEmpty() ? QString("-") : f.units);
        }
        writer.appendRow(header);

        const int rows = recs.size();

        for (int r = 0; r < rows; ++r) {
            const LogRecord *rec = recs.at(r);
            const mavlink_message_info_t *info = mavlink_get_message_info(&rec->msg);

            QVariantList row;
            row << QDateTime::fromMSecsSinceEpoch(rec->timestampUsec / 1000);
            for (int fi = 0; fi < xmsg.fields.size(); ++fi) {
                const XmtField &f = xmsg.fields.at(fi);
                const mavlink_field_info_t *finfo = findFieldInfo(info, f.name);

                QVariant raw;
                bool bSuc = fieldRawNumber(*finfo, rec->msg, &raw);
                if ((f.hasOffset || f.hasLsb) && finfo && bSuc)
                    row << raw.toDouble() * f.scale() + (f.hasOffset ? f.offset : 0.0);
                else if (finfo && bSuc)
                    row << raw;
                else
                    row << QString() << QString();
            }
            writer.appendRow(row);
        }

        if (!writer.close(&error)) {
            failures << QString("%1: %2").arg(xmsg.name, error);
        } else {
            ++fileCount;
            rowCount += rows;
        }
    }

    QApplication::restoreOverrideCursor();

    QString summary = tr("已导出 %1 个 xlsx 文件, 共 %2 行数据\n目录: %3")
                          .arg(fileCount).arg(rowCount).arg(dir);

    if (!failures.isEmpty())
        QMessageBox::warning(this, tr("导出失败"), tr("\n失败:\n") + failures.join(QLatin1Char('\n')));
    else
        QMessageBox::information(this, tr("导出完成"), summary);
}
