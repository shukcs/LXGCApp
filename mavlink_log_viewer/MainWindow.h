#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "mavlink.h"

namespace Ui {
class MainWindow;
}

// 一条日志记录
struct LogRecord
{
    qint64 timestampUsec;   // 大端序写入的微秒时间戳(UTC)
    mavlink_message_t msg;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void onExportXlsx();
    void onMsgIdSelectionChanged();
    void onRecordSelectionChanged();
private:
    void onOpenFile();
    bool parseLog(const QString &filePath);
    QString formatTimestamp(quint64 usec) const;
    QString msgName(uint32_t msgid) const;
    void showRecordDetail(const LogRecord &rec);
    void _sendUdp();
    void _initUi();
private:
    Ui::MainWindow *ui;
    class QLabel *m_tip = nullptr;
    QVector<LogRecord> m_allRecords;
    QVector<int> m_filteredIndices;
    class QUdpSocket *m_udp;
    int64_t            m_curTm;
    int                m_curSnd;
    class XmtSchema   *m_xmtSchema;
    bool               m_bSend = true;
};

#endif // MAINWINDOW_H
