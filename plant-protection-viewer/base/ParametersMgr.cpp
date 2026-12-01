#include "ParametersMgr.h"
#include "ParameterLimit.h"
#include <QDomDocument>
#include <QDomElement>
#include <QDomNode>
#include "ParamtersModel.h"

/******************************************************************
* ParametersMgr
*******************************************************************/
ParametersMgr::ParametersMgr(QObject *parent) : QObject(parent)
{
}

void ParametersMgr::LoadParameters(const QDomElement &ele)
{
    QDomElement e = ele.firstChildElement("ParameterLimit");
    while (!e.isNull())
    {
        parseParameterLimit(e);
        e = e.nextSiblingElement("ParameterLimit");
    }
}

QStringList ParametersMgr::GetGroups() const
{
    return m_params.keys();
}

QVariant ParametersMgr::stringToVariant(const QString &id, const QString &val) const
{
    QVariant ret;
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
    {
        ret = parm->ValueFromString(val);
        if (parm->IsScope() && (ret > parm->GetBiggest() || ret < parm->Getleast()))
            return QVariant();
    }
    else
    {
        auto v = m_curParams->Value(id);
        if (v.isValid())
            return ParaLimitAbs::ValueFromString(val, v.type());
    }
 
    return ret;
}

int ParametersMgr::GetVarIndex(const QString &id, const QVariant &val) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->GetValueIndex(val);

    return -1;
}

QStringList ParametersMgr::getParams(const QString &group) const
{
    QString str = group.isEmpty() ? "undef" : group;
    auto itr = m_params.find(str);
    if (itr == m_params.end())
        return QStringList();

    return itr.value().keys();
}

QString ParametersMgr::typeName(const QVariant &v)
{
    return ParaLimitAbs::TypeName(v.type());
}

QVariant ParametersMgr::typProp(const QVariant &v)
{
    switch (v.type())
    {
    case QMetaType::UChar:
        return (unsigned)v.value<uint8_t>();
    case QMetaType::SChar:
        return (int)v.value<int8_t>();
    default:
        break;
    }
    return v;
}

void ParametersMgr::SetParasModel(ParamtersModel *m)
{
    if (m_curParams != m)
    {
        m_curParams = m;
        if (m_curParams)
            m_curParams->Update();
        emit parasChanged();
    }
}

bool ParametersMgr::IsShowParam(const QString &paramID) const
{
    if (!m_search.isEmpty() && m_search != "_")
        return paramID.contains(m_search, Qt::CaseInsensitive);
    else if (!m_curButton.isEmpty())
        return paramID.startsWith(m_curButton);

    return false;
}

QString ParametersMgr::GetDescribe(const QString &paramID) const
{
    if (auto parm = _getParemeterLimit(paramID))
        return parm->GetTip();

    return QString();
}

QString ParametersMgr::GetTypeCmt(const QString &paramID, const QVariant &v) const
{
    if (auto parm = _getParemeterLimit(paramID))
        return parm->GetUint(v);

    return typeName(v);
}

QString ParametersMgr::GetButton() const
{
    return m_curButton;
}

void ParametersMgr::SetButton(const QString &str)
{
    if (m_curButton != str)
    {
        m_curButton = str;
        emit buttonChanged(str);
        if (m_curParams && m_search.isEmpty())
            m_curParams->Update();
    }
}

QString ParametersMgr::GetSearch() const
{
    return m_search;
}

void ParametersMgr::SetSearch(const QString &str)
{
    if (m_search != str)
    {
        m_search = str;
        emit searchChanged();
        if (m_curParams)
            m_curParams->Update();
    }
}

ParametersMgr::ParamType ParametersMgr::getType(const QString &id) const
{
    if (auto parm = _getParemeterLimit(id))
        return (ParamType)parm->GetType();

    return ParamUnknow;
}

QString ParametersMgr::getName(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->GetName();

    return QString();
}

bool ParametersMgr::hasParam(const QString &id, const QString &group) const
{
    return _getParemeterLimit(id, group) != NULL;
}

bool ParametersMgr::isParamReadonly(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->IsReadOnly();

    return true;
}

bool ParametersMgr::isScope(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->IsScope();

    return false;
}

bool ParametersMgr::isList(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->IsList();

    return false;
}

QString ParametersMgr::getLeast(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->ValueToString(parm->Getleast());

    return QString();
}

QString ParametersMgr::getBiggest(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->ValueToString(parm->GetBiggest());

    return QString();
}

QStringList ParametersMgr::getDscribes(const QString &id) const
{
    if (ParaLimitAbs *parm = _getParemeterLimit(id))
        return parm->GetDescribes();

//    return nullptr;
    return QStringList();
}

QAbstractItemModel * ParametersMgr::GetParasModel() const
{
    return m_curParams;
}

QString ParametersMgr::getStrValue(const QString &id, QVariant val)
{
	if (!val.isValid())
		return QString();
	if (ParaLimitAbs *parm = _getParemeterLimit(id))	
		return parm->ValueToString(val);

	return QString("%1").arg(val.toUInt()) + tr("Origin");//"原始"
}

QString ParametersMgr::GetGroup(const QString &id) const
{
    auto itr = m_params.begin();
    for (; itr != m_params.end(); ++itr)
    {
        for (ParaLimitAbs *item : itr.value())
        {
            if (item && item->GetId() == id)
                return itr.key();
        }
    }
    return QString();
}

QStringList ParametersMgr::GetAllInSameGroup(const QString &id) const
{
    auto itr = m_params.begin();
    for (; itr != m_params.end(); ++itr)
    {
        auto it = itr.value().find(id);
        if (it != itr.value().end())
            return getParams(itr.key());
    }
    return QStringList();
    
}

QStringList ParametersMgr::GetLables() const
{
    return m_labels;
}

void ParametersMgr::ParameterAdd(const QString &id)
{
    auto idx = id.indexOf("_") - 1;
    while (idx >= 0)
    {
        if ('0' <= id.at(idx) && id.at(idx) <= '9')
            idx--;
        else
            break;
    }
    if (idx >= 0)
        _addLabel(id.left(idx + 1));
}

void ParametersMgr::parseParameterLimit(const QDomElement &e)
{
    QString str = e.attribute("type");
    ParaLimitAbs *param = NULL;

    if ("float" == str)
        param = new ParameterFloat;
    else if ("int" == str)
        param = new ParameterI32;
    else if ("uint" == str)
        param = new ParameterU32;
    else if ("bool" == str)
        param = new ParameterU8;
    else if ("int8" == str)
        param = new ParameterI8;
    else if ("uint8" == str)
        param = new ParameterU8;
    else if ("int16" == str)
        param = new ParameterI16;
    else if ("uint16" == str)
        param = new ParameterU16;

    if (param)
    {
        param->ParseContent(e);
        m_params[e.attribute("group", "undef")][param->GetId()] = param;
    }
}

ParaLimitAbs *ParametersMgr::_getParemeterLimit(const QString &id, const QString &group)const
{
    if (!group.isEmpty())
    {
        auto itr = m_params.find(group);
        if (itr != m_params.end())
            return nullptr;

        auto it = itr.value().find(id);
        if (it != itr.value().end())
            return it.value();

        return nullptr;
    }
    auto itr = m_params.begin();
    for (; itr != m_params.end(); ++itr)
    {
        auto it = itr.value().find(id);
        if (it != itr.value().end())
            return it.value();
    }
    return nullptr;
}

void ParametersMgr::_addLabel(const QString &label)
{
    auto itr = m_labels.begin();
    for (; itr != m_labels.end(); ++itr)
    {
        if (*itr == label)
            return;
        if (*itr > label)
        {
            m_labels.insert(itr, label);
            emit labelsChanged();
            break;
        }
    }
    if (itr == m_labels.end())
    {
        m_labels.insert(itr, label);
        emit labelsChanged();
    }
}
