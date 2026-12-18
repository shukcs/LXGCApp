#ifndef XLSXWRITER_H
#define XLSXWRITER_H

#include <QByteArray>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVector>

// 流式 .xlsx 生成器(不依赖第三方库, 也不在内存里堆积整表数据):
//   - 打开文件后, 每 appendRow 一次就直接编码成 XML 写进 zip 条目
//   - zip 用 STORE(不压缩) + data descriptor, 所以不需要先算出大小/CRC
//   - 只有工作表名、各条目偏移/CRC/长度这类几十字节的簿记留在内存里
class XlsxWriter
{
public:
    XlsxWriter();
    ~XlsxWriter();

    bool open(const QString &path, QString *error = nullptr);
    bool addSheet(const QString &name);
    bool appendRow(int sheetIndex, const QVariantList &cells);
    bool close(QString *error = nullptr);

private:
    struct Entry
    {
        QByteArray name;
        quint32    offset = 0;
        quint32    crc = 0;
        quint32    size = 0;
    };

    bool beginEntry(const QByteArray &name);
    bool writeBytes(const QByteArray &data);
    bool endEntry();
    bool flushBuffer();
    bool writeMetaParts();

    QFile       m_file;
    QByteArray  m_buffer;          // 写入缓冲, 攒够 256KB 落盘
    QVector<Entry> m_entries;
    QStringList m_sheetNames;

    Entry   m_current;
    bool    m_entryOpen = false;
    bool    m_failed = false;
    int     m_rowCount = 0;        // 当前工作表已写行数
    quint32 m_crc = 0;
    quint32 m_size = 0;

    quint16 m_dosTime = 0;
    quint16 m_dosDate = 0;
};

#endif // XLSXWRITER_H
