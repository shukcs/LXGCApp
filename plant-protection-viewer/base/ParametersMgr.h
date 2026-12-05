#ifndef __PARAMETERS_LIMIT_H__
#define __PARAMETERS_LIMIT_H__

#include <QObject>
#include <QMap>
#include "ParameterLimit.h"

class QDomElement;
class QDomDocument;
class ParamtersModel;
class QAbstractItemModel;
class ParametersMgr : public QObject
{
    Q_OBJECT
    Q_ENUMS(ParamType)
    Q_PROPERTY(QStringList groups READ GetGroups CONSTANT)
    Q_PROPERTY(QStringList labels READ GetLables NOTIFY labelsChanged)
    Q_PROPERTY(QAbstractItemModel *params READ GetParasModel NOTIFY parasChanged)
    Q_PROPERTY(QString button READ GetButton WRITE SetButton NOTIFY buttonChanged)
    Q_PROPERTY(QString search READ GetSearch WRITE SetSearch NOTIFY searchChanged)
    Q_PROPERTY(bool custom READ GetCustom CONSTANT)
public:
    enum ParamType {
        ParamUnknow = QVariant::Invalid,
        ParamBool = QVariant::Bool,
        ParamInt = QMetaType::Long,
        ParamUInt = QMetaType::ULong,
        ParamInt8 = QMetaType::SChar,
        ParamUint8 = QMetaType::UChar,
        ParamInt16 = QMetaType::Short,
        ParamUint16 = QMetaType::UShort,
        ParamFloat = QMetaType::Float,
    };
public:
    explicit ParametersMgr(QObject *parent = NULL);
    void LoadParameters(const QDomElement &ele);

    QStringList GetGroups()const;
    QVariant stringToVariant(const QString &id, const QString &val)const;
    int GetVarIndex(const QString &id, const QVariant &val)const;

    QString GetGroup(const QString &id)const;
    QStringList GetAllInSameGroup(const QString &id)const;
    QStringList GetLables()const;
    void ParameterAdd(const QString &id);
    bool hasParam(const QString &id)const;
    void SetParasModel(ParamtersModel *m);
    bool IsShowParam(const QString &paramID)const;
    ParaLimitAbs *GetParemeterLimit(const QString &id)const;
    Q_INVOKABLE bool isParamReadonly(const QString &id)const;
    Q_INVOKABLE QStringList getParams(const QString &group)const;
    Q_INVOKABLE ParamType getType(const QString &id)const;

    static QVariant typProp(const QVariant &v);
protected:
    Q_INVOKABLE void covertLimits(const QUrl &file);

    QAbstractItemModel *GetParasModel()const;
    QString GetButton()const;
    void SetButton(const QString &str);
    QString GetSearch()const;
    void SetSearch(const QString &str);
    bool GetCustom()const;
private:
    void parseParameterLimit(const QDomElement &e);
    void _addLabel(const QString &lab);
    void setXmlContent(QDomElement &e, const ParaLimitAbs &lim);
    void setXmlContent(QDomElement &e, const QDomElement &eCust);
    void setParamOpts(QDomElement &e, const QDomElement &eCust, const ParaLimitAbs *l);
    void _addParamComments(QDomElement &e, const QStringList &keys);
    void _save(const QDomDocument &doc);
signals:
    void labelsChanged();
    void parasChanged();
    void buttonChanged(const QString &button);
    void searchChanged();
private:
    QMap<QString, ParaLimitAbs*>                    m_params;
    QStringList                                     m_labels;
    ParamtersModel                                  *m_curParams=nullptr;
    QString                                         m_curButton;
    QString                                         m_search;
};

#endif // __PARAMETER_LIMIT_H__
