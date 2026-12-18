#include "XmtSchema.h"

#include <QFile>
#include <QRegularExpression>
#include <QtMath>

#include "tinyxml.h"

#pragma execution_character_set("utf-8")

namespace {

QString elementText(const TiXmlElement *elem)
{
    if (!elem)
        return QString();
    const char *text = elem->GetText();
    return text ? QString::fromUtf8(text) : QString();
}

QString attr(const TiXmlElement *elem, const char *name)
{
    const char *v = elem->Attribute(name);
    return v ? QString::fromUtf8(v) : QString();
}

// "180/(2^31-1)" 这类表达式的递归下降求值
class ExprParser
{
public:
    explicit ExprParser(const QString &text) : m_text(text) {}

    double parse() { return expression(); }
    bool ok() const { return m_ok; }

private:
    void skipSpace()
    {
        while (m_pos < m_text.size() && m_text.at(m_pos).isSpace())
            ++m_pos;
    }

    bool accept(QChar c)
    {
        skipSpace();
        if (m_pos < m_text.size() && m_text.at(m_pos) == c)
        {
            ++m_pos;
            return true;
        }
        return false;
    }

    double expression()
    {
        double v = term();
        for (;;)
        {
            if (accept('+'))      v += term();
            else if (accept('-')) v -= term();
            else                  break;
        }
        return v;
    }

    double term()
    {
        double v = unary();
        for (;;)
        {
            if (accept('*'))
            {
                v *= unary();
            }
            else if (accept('/'))
            {
                const double d = unary();
                if (d == 0.0)
                {
                    m_ok = false;
                    return 0.0;
                }
                v /= d;
            }
            else
            {
                break;
            }
        }
        return v;
    }

    double unary()
    {
        if (accept('-')) return -unary();
        if (accept('+')) return unary();
        return power();
    }

    double power()
    {
        const double base = atom();
        if (accept('^'))
            return qPow(base, unary());       // 右结合
        return base;
    }

    double atom()
    {
        skipSpace();
        if (accept('('))
        {
            const double v = expression();
            if (!accept(')'))
                m_ok = false;
            return v;
        }

        const int start = m_pos;
        while (m_pos < m_text.size() &&
               (m_text.at(m_pos).isDigit() || m_text.at(m_pos) == QLatin1Char('.')))
            ++m_pos;

        bool ok = false;
        const double v = m_text.mid(start, m_pos - start).toDouble(&ok);
        if (!ok)
            m_ok = false;
        return v;
    }

    QString m_text;
    int     m_pos = 0;
    bool    m_ok = true;
};

} // namespace

double XmtSchema::evalExpression(const QString &expr, bool *ok)
{
    ExprParser parser(expr);
    const double v = parser.parse();
    if (ok)
        *ok = parser.ok();
    return v;
}

bool XmtSchema::load(const QString &path, QString *error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
    {
        if (error)
            *error = QObject::tr("无法打开 %1").arg(path);
        return false;
    }

    QByteArray data = file.readAll();
    file.close();
    if (data.startsWith("\xEF\xBB\xBF"))
        data.remove(0, 3);

    TiXmlDocument doc;
    if (!doc.Parse(data.constData()))
    {
        if (error)
            *error = QObject::tr("XML 解析失败 (line %1): %2")
                         .arg(doc.ErrorRow()).arg(QString::fromUtf8(doc.ErrorDesc()));
        return false;
    }

    const TiXmlElement *root = doc.RootElement();
    if (!root)
    {
        if (error)
            *error = QObject::tr("XML 没有根节点");
        return false;
    }

    static const QRegularExpression lsbRe("LSB\\s*[:：]\\s*([^,;，；]+)");
    static const QRegularExpression offsetRe("offset\\s*[:：]\\s*(-?\\d+(?:\\.\\d+)?)");
    static const QRegularExpression byteRe("字节\\s*(\\d+)\\s*[~〜\\-]\\s*(\\d+)");

    m_messages.clear();

    // 只取本文件里的 <messages>, 忽略 <include> 引用的公共定义
    for (const TiXmlElement *messages = root->FirstChildElement("messages");
         messages; messages = messages->NextSiblingElement("messages"))
    {
        for (const TiXmlElement *elem = messages->FirstChildElement("message");
             elem; elem = elem->NextSiblingElement("message"))
        {
            XmtMessage msg;
            msg.id   = attr(elem, "id").toInt();
            msg.name = attr(elem, "name");
            msg.desc = elementText(elem->FirstChildElement("description"));
            if (msg.name.isEmpty() || msg.id < 0)
                continue;

            for (const TiXmlElement *f = elem->FirstChildElement("field");
                 f; f = f->NextSiblingElement("field"))
            {
                XmtField field;
                field.name  = attr(f, "name");
                field.type  = attr(f, "type");
                field.units = attr(f, "units");
                field.desc  = elementText(f);
                if (field.name.isEmpty())
                    continue;

                const QRegularExpressionMatch lsbMatch = lsbRe.match(field.desc);
                if (lsbMatch.hasMatch())
                {
                    field.lsbExpr = lsbMatch.captured(1).trimmed();
                    bool ok = false;
                    const double v = evalExpression(field.lsbExpr, &ok);
                    if (ok)
                    {
                        field.lsb = v;
                        field.hasLsb = true;
                    }
                }

                const QRegularExpressionMatch offsetMatch = offsetRe.match(field.desc);
                if (offsetMatch.hasMatch())
                {
                    field.offset = offsetMatch.captured(1).toDouble();
                    field.hasOffset = true;
                }

                const QRegularExpressionMatch byteMatch = byteRe.match(field.desc);
                if (byteMatch.hasMatch())
                {
                    field.byteBegin = byteMatch.captured(1).toInt();
                    field.byteEnd   = byteMatch.captured(2).toInt();
                }

                msg.fields.append(field);
            }

            m_messages.append(msg);
        }
    }

    return true;
}

const XmtMessage *XmtSchema::findById(int id) const
{
    for (int i = 0; i < m_messages.size(); ++i)
    {
        if (m_messages.at(i).id == id)
            return &m_messages.at(i);
    }
    return nullptr;
}
/************************************************************************
*XmtMessage
*************************************************************************/
const XmtField * XmtMessage::getFieldByName(const QString &name)const
{
    for (auto &itr : fields)
    {
        if (itr.name == name)
            return &itr;
    }
    return nullptr;
}
