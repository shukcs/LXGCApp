#ifndef __ParamtersModel_H__
#define __ParamtersModel_H__

#include <QAbstractListModel>
#include <QMap>

class ParaLimitAbs;
class ParamFace
{
public:
    ParaLimitAbs *m_limit;
    QVariant     m_v;
    ParamFace(const QVariant &v = QVariant(), ParaLimitAbs *l = nullptr);
};

class ParamtersModel : public QAbstractListModel
{
public:
    ParamtersModel(QObject* parent = nullptr);
    ~ParamtersModel();

    void insert(const QString &key, const QVariant &v);
    const QVariant  &Value(const QString &key)const;
    const ParaLimitAbs *GetLimit(const QString &key)const;
    const QVariant &operator[](const QString &)const;
    bool Contains(const QString &)const;
    int indexOf(const QString &str, bool upBound=false);
    void SetMax(int count);
    bool IsFull()const;
    const QMap<QString, ParamFace> &AllQObject()const;
    void Update();
protected:
    int	rowCount(const QModelIndex & parent = QModelIndex())const override;
    QVariant data(const QModelIndex & index, int role = Qt::DisplayRole)const override;
    QHash<int, QByteArray> roleNames(void) const override;
    //bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole)override;
private:
    QMap<QString, ParamFace>            m_parameters;
    QVector<QString>                    m_visParameters;
    int m_maxItem = 1;
};

#endif //__ParamtersModel_H__
