#include "ParameterLimit.h"
#include <QApplication>
#include <QDomElement>
#include <QAbstractListModel>
#include <QSet>
#include "ParametersMgr.h"

static uint ip2UInt(QString ip)
{
	QStringList iplist = ip.split(".");
    if (iplist.size() != 4)
        return 0;

    uint ret = 0;
    for (int i = 0; i < 4; ++i)
    {
        int tmp = iplist.at(3-i).toUInt();
        if (tmp < 0 || tmp>255)
            return 0;
        ((uint8_t*)&ret)[i] = tmp;
    }
	return ret;
}

static QString uint2Ip(uint ip)
{
    uint8_t *tmp = (uint8_t *)&ip;
	return QString("%1.%2.%3.%4").arg(unsigned(tmp[3])).arg(unsigned(tmp[2])).arg(unsigned(tmp[1])).arg(unsigned(tmp[0]));
}

static QString intVarientToStr(const QVariant &val, int tp=ParaLimitAbs::Normal)
{
    static QSet<int> sCanCVInt = { QMetaType::LongLong, QMetaType::Int, QMetaType::Short, QMetaType::SChar };
    static QSet<int> sCanCVUInt = { QMetaType::ULongLong, QMetaType::UInt, QMetaType::UShort, QMetaType::UChar };
    if (!sCanCVInt.contains(val.type()) && !sCanCVUInt.contains(val.type()))
        return QString();

    QString ret;
    if (tp == ParaLimitAbs::Normal)
        ret = sCanCVInt.contains(val.type()) ? QString::number(val.toInt()) : QString::number(val.toUInt());
    else if (tp == ParaLimitAbs::Base16)
        ret = val.type() == QVariant::Int ? QString("%1").arg(val.toInt(), 8, 16, QChar('0')) : QString("%1").arg(val.toUInt(), 8, 16, QChar('0'));
    else if (tp == ParaLimitAbs::IPType)
        ret = uint2Ip(val.toUInt());

    return ret;
}

static QVariant intVarientFromStr(const QString &val, int tp, bool bUint=false)
{
    QVariant ret;
    if (tp == ParaLimitAbs::Normal)
        bUint ? ret.setValue<uint>(val.toUInt()) : ret.setValue<int>(val.toInt());
    else if (tp == ParaLimitAbs::Base16)
        bUint ? ret.setValue<uint>(val.toUInt(NULL, 16)) : ret.setValue<int>(val.toInt(NULL, 16));
    else if (tp == ParaLimitAbs::IPType)
        bUint ? ret.setValue<uint>(ip2UInt(val)) : ret.setValue<int>(ip2UInt(val));

    return ret;
}

class ParamOptsModel : public QAbstractListModel
{
public:
    ParamOptsModel(QObject *parent = nullptr) : QAbstractListModel(parent)
    {
    }
    void Add(const QString &opt, const QVariant &v)
    {
        m_options << QPair<QString, QVariant>(opt, v);
    }
    int Count()const
    {
        return m_options.count();
    }
    QPair<QString, QVariant> GetFirst()const
    {
        if (m_options.count() > 0)
            return m_options.first();

        return QPair<QString, QVariant>();
    }
    void SetFirst(const QString &opt, const QVariant &v)
    {
        if (m_options.size() > 1)
            m_options[0] = QPair<QString, QVariant>(opt, v);
        else
            m_options.push_front(QPair<QString, QVariant>(opt, v));
    }
    QPair<QString, QVariant> GetLast()const
    {
        if (m_options.count() > 0)
            return m_options.last();

        return QPair<QString, QVariant>();
    }
    void SetLast(const QString &opt, const QVariant &v)
    {
        if (m_options.size() > 1)
            m_options.last() = QPair<QString, QVariant>(opt, v);
        else
            m_options << QPair<QString, QVariant>(opt, v);
    }
    QString ValOption(const QVariant &v)const
    {
        for (auto &itr : m_options)
        {
            if (itr.second == v)
                return itr.first;
        }
        return QString();
    }
    QVariant OptionValue(const QString &opt)const
    {
        for (auto &itr : m_options)
        {
            if (itr.first == opt)
                return itr.second;
        }
        return QVariant();
    }
    int ValIndex(const QVariant &v)const
    {
        for (int i = 0; i < m_options.size(); ++i)
        {
            if (m_options[i].second == v)
                return i;
        }
        return -1;
    }
    QString OptsTip()
    {
        if (m_optTip.isEmpty())
        {
            for (auto &itr : m_options)
            {
                m_optTip += QString("%1: %2; ").arg(ParaLimitAbs::ValueString(itr.second), itr.first);
            }
        }
        return m_optTip;
    }
    QStringList AllOpts()const
    {
        QStringList ret;
        for (auto &itr : m_options)
        {
            ret << itr.first;
        }
        return ret;
    }
protected:
    int rowCount(const QModelIndex &parent = QModelIndex())const override
    {
        return m_options.size();
    }
    QVariant data(const QModelIndex &index, int role)const override
    {
        if (Qt::DisplayRole == role)
            return m_options[index.row()].first;
        else if (Qt::UserRole + 1 == role)
            return m_options[index.row()].second;

        return QVariant();
    }
    QHash<int, QByteArray> roleNames(void) const override
    {
        static QHash<int, QByteArray> hash = { { Qt::DisplayRole ,"modelData" },{ Qt::UserRole + 1, "value" } };
        return hash;
    }
private:
    QVector<QPair<QString, QVariant> > m_options;
    QString m_optTip;
};
/////////////////////////////////////////////////////////////////////////////////////////////
//ParaLimitAbs
/////////////////////////////////////////////////////////////////////////////////////////////
ParaLimitAbs::ParaLimitAbs() : m_stat(Normal)
{
}

QString ParaLimitAbs::GetId() const
{
    return m_id;
}

void ParaLimitAbs::SetId(const QString &id)
{
    m_id = id;
}

QString ParaLimitAbs::GetName() const
{
    return m_name;
}

void ParaLimitAbs::SetName(const QString &str)
{
    m_name = str;
}

void ParaLimitAbs::SetScope(bool b)
{
    if (b)
        m_stat |= Scope;
    else
        m_stat &= Scope;
}

bool ParaLimitAbs::IsScope() const
{
    return 0 != (m_stat & Scope);
}

void ParaLimitAbs::SetReadOnly(bool b)
{
    if (!b)
        m_stat &= ~Readonly;
    else
        m_stat |= Readonly;
}

bool ParaLimitAbs::IsReadOnly() const
{
    return m_stat & Readonly;
}

void ParaLimitAbs::SetStrict(bool b)
{
    if (!b)
        m_stat &= ~Stict;
    else
        m_stat |= Stict;
}

bool ParaLimitAbs::IsStrict() const
{
    return m_stat & Stict;
}

void ParaLimitAbs::SetList(bool b)
{
    if (!b)
        m_stat &= ~ListVal;
    else
        m_stat |= ListVal;
}

void ParaLimitAbs::initOpts()
{
    if (!m_vCanValues) m_vCanValues = new ParamOptsModel();
}

bool ParaLimitAbs::IsList() const
{
    return m_stat & ListVal;
}

void ParaLimitAbs::setShowType(int tp)
{
    int tmp = GetType();
    if ((tmp == QMetaType::Int || tmp == QMetaType::UInt) && tp<= IPType)
    {
        m_stat &= ~0x0f;
        m_stat |= tp;
    }
}

void ParaLimitAbs::parseShowType(const QString &s)
{
    if (s == "base16")
        setShowType(Base16);
    else if (s == "ip")
        setShowType(IPType);
    else
        setShowType(Normal);
}

int ParaLimitAbs::GetShowType() const
{
    int tp = GetType();
    if (tp == QMetaType::Int || tp == QMetaType::UInt)
        return m_stat & 0x0f;

    return 0;
}

void ParaLimitAbs::AddValue(const QVariant &val, const QString &describe /*= QString()*/)
{
    if (IsScope() || val.type()!= GetType())
        return;
    initOpts();
    if (m_vCanValues)
        m_vCanValues->Add(describe, val);
}

void ParaLimitAbs::SetBiggest(const QVariant &val)
{
    if (IsScope())
    {
        initOpts();
        m_vCanValues->SetLast(QString(), val);
    }
}

QVariant ParaLimitAbs::GetBiggest() const
{
    if (IsScope() && m_vCanValues)
        return m_vCanValues->GetLast().second;

    return QVariant();
}

void ParaLimitAbs::SetLeast(const QVariant &v)
{
    if (IsScope())
    {
        initOpts();
        m_vCanValues->SetFirst(QString(), v);
    }
}

QVariant ParaLimitAbs::Getleast() const
{
    if (IsScope() && m_vCanValues)
        return m_vCanValues->GetFirst().second;

    return QVariant();
}

QString ParaLimitAbs::GetTypeName() const
{
    return TypeName(GetType());
}

QStringList ParaLimitAbs::GetDescribes() const
{
    //return m_vCanValues;
    return m_vCanValues ? m_vCanValues->AllOpts() : QStringList();
}

bool ParaLimitAbs::IsInScope(const QVariant &val) const
{
    if (val.type() == GetType())
        return val >= Getleast() && val <= GetBiggest();

    return false;
}

void ParaLimitAbs::ParseContent(const QDomElement &e)
{
    SetId(e.attribute("id"));
    SetName(e.attribute("name"));
    SetReadOnly(e.attribute("readonly", "false") == "true");
    SetStrict(e.attribute("strict", "false") == "false");
    parseShowType(e.attribute("show", "normal"));
    m_desc = e.attribute("desc", QString());
    m_uint = e.attribute("unit", QString());
    bool bScope = e.hasAttribute("biggest") && e.hasAttribute("least");
    if (!parseList(e) && bScope)
    {
        SetScope(bScope);
        QVariant tmp = ValueFromString(e.attribute("biggest"));
        SetBiggest(tmp);
        tmp = ValueFromString(e.attribute("least"));
        SetLeast(tmp);
    }
}

QString ParaLimitAbs::ValueToString(const QVariant &val)const
{
    if (m_vCanValues)
        return m_vCanValues->ValOption(val);

    switch (val.type())
    {
    case QVariant::Bool:
        return val.toBool() ? ParametersMgr::tr("Yes")//"是"
            : ParametersMgr::tr("No");//"否"
    case QVariant::Int:
    case QVariant::UInt:
        return intVarientToStr(val, GetShowType());
    case QVariant::Double:
	case QMetaType::Float:
        return QString::number(val.toReal());
    default:
        break;
    }
    return QString();
}

QString ParaLimitAbs::ValueString(const QVariant &val)
{
    switch (val.type())
    {
    case QVariant::Bool:
        return val.toBool() ? "false" : "true";
    case QMetaType::LongLong:
    case QMetaType::ULongLong:
    case QMetaType::Int:
    case QMetaType::UInt:
    case QMetaType::UShort:
    case QMetaType::Short:
    case QMetaType::SChar:
    case QMetaType::UChar:
        return intVarientToStr(val);
    case QVariant::Double:
    case QMetaType::Float:
        return QString::number(val.toReal());
    default:
        break;
    }
    return "Undef";
}

QVariant ParaLimitAbs::ValueFromString(const QString &str, int tp)
{
    bool b = true;
    QVariant ret;
    switch (tp)
    {
    case QMetaType::Bool:
        ret.setValue(str.compare("true") ? false : true); break;
    case QMetaType::Int:
        ret.setValue(str.toInt(&b)); break;
    case QMetaType::UInt:
        ret.setValue(str.toUInt(&b)); break;
    case QMetaType::Double:
        ret = str.toDouble(&b); break;
    case QMetaType::Float:
        ret.setValue(str.toFloat(&b)); break;
    case QMetaType::Short:
        ret.setValue(str.toShort(&b)); break;
    case QMetaType::UShort:
        ret.setValue(str.toUShort(&b)); break;
    case QMetaType::SChar:
        ret.setValue((int8_t)str.toShort(&b)); break;
    case QMetaType::UChar:
        ret.setValue((int8_t)str.toUShort(&b)); break;
    default:
        b = false;
        break;
    }
    return b ? ret : QVariant();
}

QVariant ParaLimitAbs::ValueFromString(const QString &str)const
{
    if (m_vCanValues)
        return m_vCanValues->OptionValue(str);

    bool b = true;
    QVariant ret;
	switch (GetType())
    {
	case QMetaType::Int:
    case QMetaType::UInt:
        ret = intVarientFromStr(str, GetShowType(), QMetaType::UInt == GetType());
        break;
    default:
        return ValueFromString(str, GetType());
        break;
    }

    return b ? ret : QVariant();
}

QString ParaLimitAbs::TypeName(int tp)
{
    switch (tp)
    {
    case QVariant::Bool:
        return "Bool";
    case QVariant::Int:
        return "Int";
    case QVariant::UInt:
        return "Uint";
    case QMetaType::UChar:
        return "Uint8";
    case QMetaType::SChar:
        return "Int8";
    case QMetaType::Float:
        return "Float";
    case QMetaType::Short:
        return "Int16";
    case QMetaType::UShort:
        return "Uint16";
    default:
        break;
    }
    return "Unknow";
}

QString ParaLimitAbs::GetTip() const
{
    if (!m_desc.isEmpty())
        return m_desc;

    if (IsScope())
    {
        auto str = QApplication::translate("ParaLimitAbs", "Value scope:");
        return QString("%1, %2 %3--%4").arg(m_name, str, ValueToString(Getleast()), ValueToString(GetBiggest()));
    }
    if (m_vCanValues && m_vCanValues->Count()>0)
    {
        return QString("%1, %2 ").arg(m_name, QApplication::translate("ParaLimitAbs", "Value Select:"))+m_vCanValues->OptsTip();
    }
    return m_name;
}

QString ParaLimitAbs::GetUint(const QVariant &v) const
{
    if (m_uint.isEmpty())
        return ParametersMgr::typeName(v);

    return m_uint;
}

int ParaLimitAbs::GetValueIndex(const QVariant &v) const
{
    if (m_vCanValues)
        return m_vCanValues->ValIndex(v);

    return -1;
}

bool ParaLimitAbs::parseList(const QDomElement &e)
{
    auto ret = false;
    QString ls = e.attribute("list");
    if (!ls.isEmpty())
    {
        SetList(true);
        for (const QString &itr : ls.split(";", QString::SkipEmptyParts))
        {
            QStringList ls = itr.split(":", QString::SkipEmptyParts);
            QVariant tmp = ValueFromString(ls.first());
            AddValue(tmp, ls.size() > 1 ? ls.last() : QString());
        }
        ret = true;
    }
    else
    {
        QDomElement eVals = e.firstChildElement("value");
        while (!eVals.isNull())
        {
            SetList(true);
            QVariant tmp = ValueFromString(eVals.attribute("code"), GetType());
            AddValue(tmp, eVals.text());
            eVals = eVals.nextSiblingElement("value");
            ret = true;
        }
    }
    return ret;
}
