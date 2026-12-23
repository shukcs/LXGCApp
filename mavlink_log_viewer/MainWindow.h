#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "mavlink.h"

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
    void setupUi();
    QString formatTimestamp(quint64 usec) const;
    QString msgName(uint32_t msgid) const;
    void showRecordDetail(const LogRecord &rec);
    void _sendUdp();
private:
    // 全部记录
    QVector<LogRecord> m_allRecords;
    // 当前筛选后显示的记录在 m_allRecords 里的索引
    QVector<int> m_filteredIndices;

    // UI 控件(裸指针, 父对象自动销毁)
    class QLabel     *m_fileLabel;
    class QLabel     *m_summaryLabel;
    class QTableWidget *m_msgIdTable;
    class QTableWidget *m_recordTable;
    class QTableWidget *m_fieldTable;
    class QProgressBar  *m_bar;
    class QUdpSocket    *m_udp;
    int64_t             m_curTm;
    int                 m_curSnd;
    class XmtSchema     *m_xmtSchema;
    bool                m_bSend=true;
};

#endif // MAINWINDOW_H
