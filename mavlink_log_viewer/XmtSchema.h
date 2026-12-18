#ifndef XMTSCHEMA_H
#define XMTSCHEMA_H

#include <QString>
#include <QVector>

// xmt.xml 中一个 <field>
struct XmtField
{
    QString name;
    QString type;
    QString units;
    QString desc;          // <field> 的文本内容
    QString lsbExpr;       // "LSB:" 后面的原始表达式
    double  lsb = 1.0;     // 表达式求值结果
    bool    hasLsb = false;
    double  offset = 0.0;  // "offset:" 后的值
    bool    hasOffset = false;
    int     byteBegin = 0; // 说明里的 "字节 5~8"
    int     byteEnd = 0;

    double scale() const { return hasLsb ? lsb : 1.0; }
};

// xmt.xml 中一个 <message>
struct XmtMessage
{
    int     id = -1;
    QString name;
    QString desc;
    QVector<XmtField> fields;
    const XmtField *getFieldByName(const QString &name)const;
};

class XmtSchema
{
public:
    bool load(const QString &path, QString *error = nullptr);

    const QVector<XmtMessage> &messages() const { return m_messages; }
    const XmtMessage *findById(int id) const;

    // 求值 "180/(2^31-1)" 这类 LSB 表达式
    static double evalExpression(const QString &expr, bool *ok = nullptr);
private:
    QVector<XmtMessage> m_messages;
};

#endif // XMTSCHEMA_H
