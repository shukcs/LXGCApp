#ifndef XLSXWRITER_H
#define XLSXWRITER_H

#include <QByteArray>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVector>

class QTemporaryFile;

// 流式 .xlsx 生成器(不依赖第三方库):
//   - 每 appendRow 一次就把该行编码成 XML 落到临时文件, 内存只保留写缓冲
//   - close() 时按 OPC 规范组装 zip:
//       * [Content_Types].xml 必须是包内第一个 part
//       * 所有条目用普通 local header(不含 data descriptor), Excel 兼容性最好
//   - 工作表数据先从临时文件流式拷进 zip, 拷完即删
class XlsxWriter
{
public:
    XlsxWriter();
    ~XlsxWriter();

    // 必须预先给出全部工作表名: [Content_Types].xml 要放在包首, 需要提前知道表数量
    bool open(const QString &path, const QStringList &sheetNames, QString *error = nullptr);
    bool startSheet();
    bool nextSheet();
    bool appendRow(const QVariantList &cells);
    bool close(QString *error = nullptr);
private:
    struct Sheet
    {
        QString         name;
        QTemporaryFile *file = nullptr;
        quint32         crc = 0;
        quint32         size = 0;
        int             rows = 0;
    };

    struct Entry
    {
        QByteArray name;
        quint32    offset = 0;
        quint32    crc = 0;
        quint32    size = 0;
    };

    bool flushBuffer();
    bool finishSheet();
    bool writeEntry(const QByteArray &name, const QByteArray &data);
    bool writeEntryFromFile(const QByteArray &name, QTemporaryFile *file,
                            quint32 crc, quint32 size);
    bool writeMetaParts();
    void releaseSheets();

    QFile          m_file;
    QVector<Sheet> m_sheets;
    QVector<Entry> m_entries;
    QByteArray     m_buffer;

    int     m_currentSheet = -1;
    int     m_nextSheet = -1;
    bool    m_failed = false;
    quint16 m_dosTime = 0;
    quint16 m_dosDate = 0;
};

#endif // XLSXWRITER_H
