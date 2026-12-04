#include "ParamtersModel.h"
#include <QDebug>
#include <QQmlEngine>
#include "ParametersMgr.h"
#include <VGApplication.h>

#define ValueRole  Qt::UserRole+1
#define ValueType  Qt::UserRole+2
#define VisiRole  Qt::UserRole+3
#define Limit     Qt::UserRole+4

ParamFace::ParamFace(const QVariant &v, ParaLimitAbs *l) : m_limit(l), m_v(v)
{
}
/***************************************************************************************
*ParamtersModel
***************************************************************************************/
ParamtersModel::ParamtersModel(QObject* p) : QAbstractListModel(p)
{
}

ParamtersModel::~ParamtersModel()
{
}

void ParamtersModel::insert(const QString &key, const QVariant &v)
{
    auto itr = m_parameters.find(key);
    if (itr == m_parameters.end())
    {
        m_parameters[key] = ParamFace(v, qvgApp->parameters()->GetParemeterLimit(key));
        if (qvgApp->parameters()->IsShowParam(key))
        {
            int idx = indexOf(key, true);
            beginInsertRows(QModelIndex(), idx, idx);
            m_visParameters.insert(idx, key);
            endInsertRows();
        }
    }
    else if (itr.value().m_v != v)
    {
        itr.value().m_v = v;
        int idx = indexOf(key);
        emit dataChanged(index(idx), index(idx));
    }
}

const QVariant &ParamtersModel::Value(const QString &key)const
{
    auto itr = m_parameters.find(key);
    if (itr != m_parameters.end())
        return itr.value().m_v;

    static QVariant v;
    return v;
}

const ParaLimitAbs * ParamtersModel::GetLimit(const QString &key) const
{
    auto itr = m_parameters.find(key);
    if (itr != m_parameters.end())
        return itr.value().m_limit;

    return nullptr;
}

const QVariant &ParamtersModel::operator[](const QString &key)const
{
    return Value(key);
}

bool ParamtersModel::Contains(const QString &key) const
{
    auto itr = m_parameters.find(key);
    return (itr != m_parameters.end());
}

int ParamtersModel::indexOf(const QString &str, bool upBound)
{
    int ret = 0;
    for (auto &itr : m_visParameters)
    {
        if (str == itr)
            return ret;

        if (str < itr)
            return upBound ? ret : -1;

        ++ret;
    }
    return upBound ? ret : -1;
}

void ParamtersModel::SetMax(int count)
{
    if (count>m_maxItem)
        m_maxItem = count;
}

bool ParamtersModel::IsFull() const
{
    return m_maxItem <= m_parameters.count();
}

const QMap<QString, ParamFace> &ParamtersModel::AllQObject() const
{
    return m_parameters;
}

void ParamtersModel::Update()
{
    QVector<QString> ins;
    for (auto itr = m_parameters.begin(); itr != m_parameters.end(); ++itr)
    {
        if (qvgApp->parameters()->IsShowParam(itr.key()))
            ins << itr.key();
    }
    m_visParameters = ins;
    beginResetModel();
    endResetModel();
}

int ParamtersModel::rowCount(const QModelIndex &/*= QModelIndex()*/) const
{
    return m_visParameters.size();
}

QVariant ParamtersModel::data(const QModelIndex & index, int role /*= Qt::DisplayRole*/) const
{
    QVariant ret;
    auto row = index.row();
    if (row < 0 || row >= m_visParameters.count())
        return ret;

    auto itr = m_parameters.find(m_visParameters.at(row));
    if (itr == m_parameters.end())
        return ret;

    switch (role)
    {
    case Qt::DisplayRole:
        return itr.key();
    case ValueRole:
        return ParametersMgr::typProp(itr->m_v);
    case ValueType:
        return itr->m_limit ? itr->m_limit->GetTypeDsc() : ParaLimitAbs::TypeName(itr->m_v.type());
    case Limit:
        return QVariant::fromValue<QObject *>(itr->m_limit);
    default:
        break;
    }
    return QVariant();
}

QHash<int, QByteArray> ParamtersModel::roleNames(void) const
{
    static QHash<int, QByteArray> hash = { { ValueRole ,"object" },{ Qt::DisplayRole,"idText" }
        , { ValueType, "valType"}, { Limit, "limit"}
    };
    return hash;
}
