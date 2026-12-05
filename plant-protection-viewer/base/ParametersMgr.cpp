#include "ParametersMgr.h"
#include <QDomDocument>
#include <QDomElement>
#include <QDomNode>
#include <QUrl>
#include <QFile>
#include <QSet>
#include <QTextStream>
#include "VGApplication.h"
#include "ParameterLimit.h"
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
    QSet<QString> st;
    for (auto &itr : m_params)
    {
        st << itr->GetGroup();
    }
    return st.toList();
}

QVariant ParametersMgr::stringToVariant(const QString &id, const QString &val) const
{
    QVariant ret;
    if (ParaLimitAbs *parm = GetParemeterLimit(id))
    {
        ret = parm->ValueFrom(val);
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
    if (ParaLimitAbs *parm = GetParemeterLimit(id))
        return parm->GetValueIndex(val);

    return -1;
}

QStringList ParametersMgr::getParams(const QString &group) const
{
    QStringList ret;
    for (auto &itr : m_params)
    {
        if (group == itr->GetGroup())
            ret << itr->GetId();
    }

    return ret;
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

ParaLimitAbs *ParametersMgr::GetParemeterLimit(const QString &id)const
{
    auto itr = m_params.find(id);
    if (itr != m_params.end())
        return *itr;

    return nullptr;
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

bool ParametersMgr::GetCustom() const
{
    return qvgApp->IsCusttomParamLimits();
}

ParametersMgr::ParamType ParametersMgr::getType(const QString &id) const
{
    if (auto parm = GetParemeterLimit(id))
        return (ParamType)parm->GetType();

    return ParamUnknow;
}

bool ParametersMgr::hasParam(const QString &id) const
{
    return GetParemeterLimit(id) != nullptr;
}

bool ParametersMgr::isParamReadonly(const QString &id) const
{
    if (ParaLimitAbs *parm = GetParemeterLimit(id))
        return parm->IsReadOnly();

    return true;
}

void ParametersMgr::covertLimits(const QUrl &url)
{
    QString stF = url.toLocalFile();
    QFile f(stF);
    if (f.open(QIODevice::ReadOnly))
    {
        QDomDocument dc;
        dc.setContent(&f);
        QDomElement rootF = dc.firstChildElement();
        if (rootF.isNull())
            return;

        QDomDocument doc;
        QDomProcessingInstruction cmt = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
        doc.appendChild(cmt); // 追加到文档最前面
        QDomElement root;
        auto paramCommentKeys = m_params.keys();
        auto eleL = rootF.firstChildElement();
        while (!eleL.isNull())
        {
            auto eleParams = eleL.firstChildElement("parameters");
            while (!eleParams.isNull())
            {
                auto ele = eleParams.firstChildElement("param");
                while (!ele.isNull())
                {
                    auto strLs = m_curParams ? ele.attribute("name").split(":", QString::SkipEmptyParts) : QStringList();
                    auto id = !strLs.isEmpty() ? strLs.last() : QString();
                    if (!id.isEmpty() && m_curParams->Contains(id))
                    {
                        if (root.isNull())
                            root = doc.createElement("recource");

                        QDomElement tag = doc.createElement("ParameterLimit");
                        auto lim = m_curParams->GetLimit(id);
                        if (lim)
                            setXmlContent(tag, *lim);
                        else
                            setXmlContent(tag, ele);
                        setParamOpts(tag, ele.firstChildElement("values"), lim);
                        tag.setAttribute("type", ParaLimitAbs::TypeName(m_curParams->Value(id).type()).toLower());
                        tag.setAttribute("id", id);
                        root.appendChild(tag);
                        paramCommentKeys.removeAll(id);
                    }
                    ele = ele.nextSiblingElement("param");
                }
                eleParams = eleParams.nextSiblingElement("parameters");
            }
            eleL = eleL.nextSiblingElement();
        }
        if (!root.isNull())
        {
            _addParamComments(root, paramCommentKeys);
            doc.appendChild(root);
            _save(doc);
        }
    }
}

QAbstractItemModel * ParametersMgr::GetParasModel() const
{
    return m_curParams;
}

QString ParametersMgr::GetGroup(const QString &id) const
{
    auto itr = m_params.find(id);
    if (itr != m_params.end() && itr.value())
        return itr.value()->GetGroup();

    return QString();
}

QStringList ParametersMgr::GetAllInSameGroup(const QString &id) const
{
    auto itr = m_params.find(id);
    if (itr!= m_params.end() && *itr)
        return getParams(itr.value()->GetGroup());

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
    QString str = e.attribute("type").toLower();
    ParaLimitAbs *param = NULL;

    if ("float" == str)
        param = new ParameterFloat(this);
    else if ("int" == str)
        param = new ParameterI32(this);
    else if ("uint" == str)
        param = new ParameterU32(this);
    else if ("bool" == str)
        param = new ParameterU8(this);
    else if ("int8" == str)
        param = new ParameterI8(this);
    else if ("uint8" == str)
        param = new ParameterU8(this);
    else if ("int16" == str)
        param = new ParameterI16(this);
    else if ("uint16" == str)
        param = new ParameterU16(this);

    if (param)
    {
        param->ParseContent(e);
        m_params[param->GetId()] = param;
    }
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

void ParametersMgr::setXmlContent(QDomElement &tag, const ParaLimitAbs &lim)
{
    auto uni = lim.GetUint();
    tag.setAttribute("type", ParaLimitAbs::TypeName(lim.GetType()).toLower());
    tag.setAttribute("id", lim.GetId());
    if (!uni.isEmpty())
        tag.setAttribute("unit", uni);
    tag.setAttribute("name", lim.GetName());
    uni = lim.GetDesc();
    if (!uni.isEmpty())
        tag.setAttribute("desc", uni);
    uni = lim.GetGroup();
    if (!uni.isEmpty())
        tag.setAttribute("group", uni);

    if (lim.GetShowType() > 0)
        tag.setAttribute("show", ParaLimitAbs::ShowTypeString(lim.GetShowType()));
    if (lim.IsReadOnly())
        tag.setAttribute("readonly", "true");
    if (lim.IsScope())
    {
        tag.setAttribute("least", ParaLimitAbs::ValueString(lim.Getleast()));
        tag.setAttribute("biggest", ParaLimitAbs::ValueString(lim.GetBiggest()));
    }
}

void ParametersMgr::setXmlContent(QDomElement &tag, const QDomElement &eCust)
{
    tag.setAttribute("name", eCust.attribute("humanName"));
    tag.setAttribute("desc", eCust.attribute("documentation"));
    auto eChild = eCust.firstChildElement();
    while (!eChild.isNull())
    {
        if (eChild.tagName() != "field")
        {
            if (eChild.attribute("name") == "Values")
            {
                auto str = tag.attribute("desc");
                if (!str.endsWith(tr(".")))
                    str += tr(".");
                str += eChild.text();
                tag.setAttribute("desc", str);
            }
            else if (eChild.attribute("name") == "Range")
            {
                auto ls = eChild.text().split(" ", QString::SkipEmptyParts);
                if (ls.size() == 2)
                {
                    tag.setAttribute("least", ls.first());
                    tag.setAttribute("biggest", ls.last());
                }
            }
            else if (eChild.attribute("name") == "Units")
            {
                tag.setAttribute("unit", eChild.text());
            }

        }
        eChild = eChild.nextSiblingElement();
    }
}

void ParametersMgr::setParamOpts(QDomElement &tag, const QDomElement &eCust, const ParaLimitAbs *l)
{
    if (l && l->CountOpts() > 0)
    {
        QDomDocument doc;
        for (auto itr : *l->GetOpts())
        {
            QDomElement e = doc.createElement("value");
            e.setAttribute("code", ParaLimitAbs::ValueString(itr.second));
            e.appendChild(doc.createTextNode(itr.first));
            tag.appendChild(e);
        }
    }
    else if (!eCust.isNull())
    {
        QDomDocument doc;
        auto e = eCust.firstChildElement("value");
        while (!e.isNull())
        {
            auto eTmp = doc.createElement("value");
            eTmp.setAttribute("code", e.attribute("code"));
            eTmp.appendChild(doc.createTextNode(e.text()));
            tag.appendChild(eTmp);

            e = e.nextSiblingElement("value");
        }
    }
}

void ParametersMgr::_addParamComments(QDomElement &root, const QStringList &keys)
{
    QDomDocument doc;
    for (auto &itr : keys)
    {
        if (auto lim = GetParemeterLimit(itr))
        {
            QDomElement tag = doc.createElement("ParameterLimit");
            setXmlContent(tag, *lim);
            setParamOpts(tag, QDomElement(), lim);
            root.appendChild(tag);
        }
    }
}

void ParametersMgr::_save(const QDomDocument &doc)
{
    QFile f(qvgApp->AppFile("UavParameterLimits.xml"));
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        QTextStream st;
        st.setDevice(&f);
        st.setCodec("UTF-8");
        doc.save(st, 4);
        f.close();
    }
}
