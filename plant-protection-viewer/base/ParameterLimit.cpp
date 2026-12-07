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
    const QVector<QPair<QString, QVariant> > &Opts()const
    {
        return m_options;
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
ParaLimitAbs::ParaLimitAbs(QObject *p) : QObject(p), m_stat(Normal)
{
}

QString ParaLimitAbs::GetId() const
{
    return m_id;
}

QString ParaLimitAbs::GetName() const
{
     return m_name;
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

void ParaLimitAbs::SetList(bool b)
{
    if (!b)
        m_stat &= ~ListVal;
    else
        m_stat |= ListVal;
}

QString ParaLimitAbs::GetTypeDsc() const
{
    if (m_uint.isEmpty())
        return ParaLimitAbs::TypeName(GetType());

    return m_uint;
}

QAbstractItemModel * ParaLimitAbs::GetOptions() const
{
    return m_vCanValues;
}

void ParaLimitAbs::_initOpts()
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
    if (ShowTypeString(Base16) == s)
        setShowType(Base16);
    else if (ShowTypeString(IPType) == s)
        setShowType(IPType);
    else
        setShowType(Normal);
}

int ParaLimitAbs::GetShowType() const
{
    int tp = GetType();
    if (tp == QMetaType::Int || tp == QMetaType::UInt)
        return m_stat & 0x0f;

    return Normal;
}

const QVector<QPair<QString, QVariant> > * ParaLimitAbs::GetOpts() const
{
    return (m_vCanValues&&IsList()) ? &m_vCanValues->Opts() : nullptr;
}

int ParaLimitAbs::CountOpts() const
{
    return (m_vCanValues&&IsList()) ? m_vCanValues->Count() : 0;
}

void ParaLimitAbs::AddValue(const QVariant &val, const QString &describe /*= QString()*/)
{
    if (IsScope() || val.type()!= GetType())
        return;
    _initOpts();
    if (m_vCanValues)
        m_vCanValues->Add(describe, val);
}

void ParaLimitAbs::SetBiggest(const QVariant &val)
{
    if (IsScope())
    {
        _initOpts();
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
        _initOpts();
        m_vCanValues->SetFirst(QString(), v);
    }
}

QVariant ParaLimitAbs::Getleast() const
{
    if (IsScope() && m_vCanValues)
        return m_vCanValues->GetFirst().second;

    return QVariant();
}

int ParaLimitAbs::GetType() const
{
    return QVariant::Invalid;
}

bool ParaLimitAbs::IsInScope(const QVariant &val) const
{
    if (val.type() == GetType())
        return val >= Getleast() && val <= GetBiggest();

    return false;
}

void ParaLimitAbs::ParseContent(const QDomElement &e)
{
    m_id = e.attribute("id");
    if (m_id.isEmpty())
        return;

    auto strTmp = e.attribute("name");
    if (!strTmp.isEmpty())
        m_name = QApplication::translate(m_id.toUtf8().data(), strTmp.toUtf8().data());
    m_group = e.attribute("group", "undef");
    SetReadOnly(e.attribute("readonly", "false") == "true");
    parseShowType(e.attribute("show", "normal"));
    strTmp = e.attribute("desc", QString());
    if (!strTmp.isEmpty())
        m_desc = QApplication::translate(m_id.toUtf8().data(), strTmp.toUtf8().data());

    m_uint = e.attribute("unit", QString());
    bool bScope = e.hasAttribute("biggest") && e.hasAttribute("least");
    if (!parseList(e) && bScope)
    {
        SetScope(true);
        QVariant tmp = ValueFrom(e.attribute("biggest"));
        SetBiggest(tmp);
        tmp = ValueFrom(e.attribute("least"));
        SetLeast(tmp);
    }
}

const QString & ParaLimitAbs::GetDesc() const
{
    return m_desc;
}

QString ParaLimitAbs::ValueString(const QVariant &val)
{
    switch (val.type())
    {
    case QVariant::Bool:
        return val.toBool() ? "false" : "true";
    case QMetaType::LongLong:
    case QMetaType::Int:
    case QMetaType::Long:
    case QMetaType::Short:
    case QMetaType::SChar:
        return QString::number(val.toInt());
    case QMetaType::ULongLong:
    case QMetaType::UInt:
    case QMetaType::ULong:
    case QMetaType::UShort:
    case QMetaType::UChar:
        return QString::number(val.toUInt());
    case QVariant::Double:
    case QMetaType::Float:
        return QString::number(val.toReal());
    default:
        break;
    }
    return "Undef";
}

QString ParaLimitAbs::ShowTypeString(int t)
{
    switch (t)
    {
    case Normal:
        return "normal";
    case Base16:
        return "base16";
    case IPType:
        return "ip";
    default:
        break;
    }
    return QString();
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
    case QMetaType::Long:
        ret.setValue(str.toLong(&b)); break;
    case QMetaType::LongLong:
        ret.setValue(str.toLongLong(&b)); break;
    case QMetaType::ULong:
        ret.setValue(str.toULong(&b)); break;
    case QMetaType::ULongLong:
        ret.setValue(str.toULongLong(&b)); break;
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

QVariant ParaLimitAbs::ValueFrom(const QString &str)const
{
    if (IsList() && m_vCanValues)
        return m_vCanValues->OptionValue(str);

    bool b = true;
    QVariant ret;
	switch (GetType())
    {
	case QMetaType::Int:
    case QMetaType::UInt:
        ret = intVarientFromStr(str, GetShowType(), QMetaType::UInt==GetType());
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
    case QMetaType::Int:
    case QMetaType::Long:
        return "Int";
    case QMetaType::UInt:
    case QMetaType::ULong:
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

QString ParaLimitAbs::GetTipDetail() const
{
    if (!m_desc.isEmpty())
        return m_desc;

    if (IsScope())
        return GetTip();
    else if (m_vCanValues && m_vCanValues->Count()>0)
        return QString("%1, %2 ").arg(m_name, QApplication::translate("ParaLimitAbs", "Value Select:")) + m_vCanValues->OptsTip();

    return m_name;
}

QString ParaLimitAbs::GetTip() const
{
    if (!IsScope())
        return m_name;

    auto str = QApplication::translate("ParaLimitAbs", "Value scope:");
    return QString("%1, %2 %3--%4 (%5)").arg(m_name, str, ValueString(Getleast()), ValueString(GetBiggest()), GetTypeDsc());
}

QString ParaLimitAbs::GetUint() const
{
    return m_uint;
}

int ParaLimitAbs::GetValueIndex(const QVariant &v) const
{
    if (m_vCanValues)
        return m_vCanValues->ValIndex(v);

    return -1;
}

QString ParaLimitAbs::GetGroup() const
{
    return m_group;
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
            QVariant tmp = ValueFromString(ls.first(), GetType());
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
            auto str = eVals.text();
            if (!str.isEmpty())
                str = QApplication::translate(m_id.toUtf8().data(), str.toUtf8().data());
            AddValue(tmp, str);
            eVals = eVals.nextSiblingElement("value");
            ret = true;
        }
    }
    return ret;
}
