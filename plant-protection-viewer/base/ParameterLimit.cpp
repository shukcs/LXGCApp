#include "ParameterLimit.h"
#include <VGApplication.h>
#include <QDomElement>
#include <QDomDocument>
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
    struct OptStruct
    {
        QString name;
        QVariant value;
        QString nameSrc;
        OptStruct(const QString &n=QString(), const QVariant &v=QVariant(), const QString &src = QString()) :name(n), value(v), nameSrc(src){}
    };
public:
    ParamOptsModel(QObject *parent = nullptr) : QAbstractListModel(parent)
    {
    }
    void Add(const QString &opt, const QVariant &v, const QString &src = QString())
    {
        for (int i = 0; i < m_options.size(); ++i)
        {
            if (v < m_options[i].value)
            {
                m_options.insert(i, OptStruct(opt, v, src));
                return;
            }
        }
        m_options.insert(m_options.size(), OptStruct(opt, v, src));
    }
    int Count()const
    {
        return m_options.count();
    }
    QVariant GetFirst()const
    {
        if (m_options.count() > 0)
            return m_options.first().value;

        return QVariant();
    }
    void SetFirst(const QString &opt, const QVariant &v)
    {
        if (m_options.size() > 1)
            m_options[0] = OptStruct(opt, v);
        else
            m_options.push_front(OptStruct(opt, v));
    }
    QVariant GetLast()const
    {
        if (m_options.count() > 0)
            return m_options.last().value;

        return QVariant();
    }
    void SetLast(const QString &opt, const QVariant &v)
    {
        if (m_options.size() > 1)
            m_options.last() = OptStruct(opt, v);
        else
            m_options << OptStruct(opt, v);
    }
    QString ValOption(const QVariant &v)const
    {
        for (auto &itr : m_options)
        {
            if (itr.value == v)
                return itr.name;
        }
        return QString();
    }
    OptStruct *OptionStruct(const QString &opt)
    {
        for (auto &itr : m_options)
        {
            if (itr.name == opt)
                return &itr;
        }
        return nullptr;
    }
    int ValIndex(const QVariant &v)const
    {
        for (int i = 0; i < m_options.size(); ++i)
        {
            if (m_options[i].value == v)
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
                m_optTip += QString("%1: %2; ").arg(ParaLimitAbs::ValueString(itr.value), itr.name);
            }
        }
        return m_optTip;
    }
protected:
    int rowCount(const QModelIndex &parent = QModelIndex())const override
    {
        return m_options.size();
    }
    QVariant data(const QModelIndex &index, int role)const override
    {
        if (Qt::DisplayRole == role)
            return m_options[index.row()].name;
        else if (Qt::UserRole + 1 == role)
            return m_options[index.row()].value;

        return QVariant();
    }
    QHash<int, QByteArray> roleNames(void) const override
    {
        static QHash<int, QByteArray> hash = { { Qt::DisplayRole ,"modelData" },{ Qt::UserRole + 1, "value" } };
        return hash;
    }
private:
    friend class ParaLimitAbs;
    QVector<OptStruct> m_options;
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

void ParaLimitAbs::_initTsContext(QVector<QString> &src, QVector<QString> &ts)
{
    src << m_descSrc << m_nameSrc;
    ts << m_desc << m_name;
    if (!m_groupSrc.isEmpty())
    {
        src << m_groupSrc;
        ts << m_group;
    }
    if (!m_uintSrc.isEmpty())
    {
        src << m_uintSrc;
        ts << m_uint;
    }
    if (IsList() && m_vCanValues)
    {
        for (auto itr : m_vCanValues->m_options)
        {
            src << itr.nameSrc;
            ts << itr.name;
        }
    }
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

QString ParaLimitAbs::getTranslate(const QString &s)
{
    if (!s.isEmpty())
        return QApplication::translate(m_id.toUtf8().data(), s.toUtf8().data());

    return QString();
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

int ParaLimitAbs::CountOpts() const
{
    return (m_vCanValues&&IsList()) ? m_vCanValues->Count() : 0;
}

void ParaLimitAbs::AddValue(const QVariant &val, const QString &describe, const QString &src)
{
    if (IsScope() || val.type()!= GetType())
        return;
    _initOpts();
    if (m_vCanValues)
        m_vCanValues->Add(describe, val, src);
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
        return m_vCanValues->GetLast();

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
        return m_vCanValues->GetFirst();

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

    m_nameSrc = e.attribute("name");
    m_name = getTranslate(m_nameSrc);
    m_groupSrc = e.attribute("group");
    m_group = getTranslate(m_groupSrc);
    if ("BRD_SERIAL_NUM" == m_id)
        SetReadOnly(!qvgApp->IsCusttomParamLimits());
    else
        SetReadOnly(e.attribute("readonly", "false") == "true");

    parseShowType(e.attribute("show", "normal"));
    m_descSrc = e.attribute("desc");
    m_desc = getTranslate(m_descSrc);
    m_uintSrc = e.attribute("unit");
    m_uint = getTranslate(m_uintSrc);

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
    if (auto st = (IsList() && m_vCanValues)  ? m_vCanValues->OptionStruct(str) :  nullptr)
        return st->value;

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

bool ParaLimitAbs::SaveOpts(QDomElement &tag) const
{
    if (!IsList() || !m_vCanValues || m_vCanValues->Count() < 0)
        return false;

    QDomDocument doc;
    for (auto itr : m_vCanValues->m_options)
    {
        QDomElement e = doc.createElement("value");
        e.setAttribute("code", ParaLimitAbs::ValueString(itr.value));
        e.appendChild(doc.createTextNode(itr.name));
        tag.appendChild(e);
    }
    return m_vCanValues->m_options.size() > 0;
}

void ParaLimitAbs::setXmlContent(QDomElement &tag, const QDomElement &cust)
{
    tag.setAttribute("type", TypeName(GetType()).toLower());
    tag.setAttribute("id", m_id);
    if (!m_uintSrc.isEmpty())
        tag.setAttribute("unit", m_uintSrc);
    if (m_nameSrc == m_name&&!cust.isNull() && cust.hasAttribute("humanName"))
        m_nameSrc = cust.attribute("humanName");
    tag.setAttribute("name", m_nameSrc);
    if (!m_descSrc.isEmpty() && m_descSrc==m_desc&&!cust.isNull() && cust.hasAttribute("documentation"))
        m_descSrc = cust.attribute("documentation");
    tag.setAttribute("desc", m_descSrc);

    if (!m_groupSrc.isEmpty())
        tag.setAttribute("group", m_groupSrc);

    if (GetShowType() > 0)
        tag.setAttribute("show", ParaLimitAbs::ShowTypeString(GetShowType()));
    if (IsReadOnly())
        tag.setAttribute("readonly", "true");
    if (IsScope())
    {
        tag.setAttribute("least", ParaLimitAbs::ValueString(Getleast()));
        tag.setAttribute("biggest", ParaLimitAbs::ValueString(GetBiggest()));
    }
    auto eValues = (IsList() && m_vCanValues) ? cust.firstChildElement("values") : QDomElement();
    if (!eValues.isNull())
    {
        for (auto e = eValues.firstChildElement("value"); !e.isNull(); e = e.nextSiblingElement("value"))
        {
            auto v = ValueFromString(e.attribute("code"), GetType());
            auto idx = m_vCanValues->ValIndex(v);
            if (idx >= 0)
                m_vCanValues->m_options[idx].nameSrc = e.text();
            else
                m_vCanValues->Add(e.text(), v, e.text());
        }
    }
}

void ParaLimitAbs::saveToTs(QDomElement &tag)
{
    QVector<QString> src;
    QVector<QString> ts;
    _initTsContext(src, ts);
    if (ts.isEmpty())
        return;

    QDomDocument doc;
    auto eName = doc.createElement("name");
    eName.appendChild(doc.createTextNode(m_id));
    tag.appendChild(eName);
    for (int i = 0; i < src.size(); ++i)
    {
        if (src[i] == ts[i]) continue;
        auto eMS = doc.createElement("message");

        auto eSrc = doc.createElement("source");
        eSrc.appendChild(doc.createTextNode(src[i]));
        eMS.appendChild(eSrc);
        auto eTr = doc.createElement("translation");
        eTr.appendChild(doc.createTextNode(ts[i]));
        eMS.appendChild(eTr);

        tag.appendChild(eMS);
    }
}

QString ParaLimitAbs::GetGroup() const
{
    return m_group;
}

bool ParaLimitAbs::parseList(const QDomElement &e)
{
    auto ret = false;
    QString ls = e.attribute("list");
    SetList(true);
    if (!ls.isEmpty())
    {
        for (const QString &itr : ls.split(";", QString::SkipEmptyParts))
        {
            QStringList ls = itr.split(":", QString::SkipEmptyParts);
            if (ls.size() < 2) continue;
            QVariant tmp = ValueFromString(ls.first(), GetType());
            AddValue(tmp, ls.last(), ls.last());
        }
        ret = true;
    }
    else
    {
        auto eVals = e.firstChildElement("value");
        for (auto eVals = e.firstChildElement("value"); !eVals.isNull(); eVals = eVals.nextSiblingElement("value"))
        {
            QVariant tmp = ValueFromString(eVals.attribute("code"), GetType());
            AddValue(tmp, getTranslate(eVals.text()), eVals.text());
            ret = true;
        }
    }
    if (!ret)
        SetList(false);
    return ret;
}
