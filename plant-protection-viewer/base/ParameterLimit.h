#ifndef __PARAMETER_LIMIT_H__
#define __PARAMETER_LIMIT_H__

#include <QVariant>
#include <QString>
#include <QPair>
#include <QList>
#include <QMetaType>

class QDomElement;
class QAbstractItemModel;
class ParamOptsModel;
class ParaLimitAbs
{
    //Q_GADGET
    //Q_PROPERTY(bool scope READ IsScope CONSTANT)
    //Q_PROPERTY(bool list READ IsList CONSTANT)
    //Q_PROPERTY(QString id READ GetId CONSTANT)
    //Q_PROPERTY(QString name READ GetName CONSTANT)
    //Q_PROPERTY(QString typeName READ GetTypeName CONSTANT)
    //Q_PROPERTY(QStringList decs GetDescribes CONSTANT)
public:
    enum ParamStat{
        Normal,
        Base16,
        IPType,
        Readonly = 1<<4,
        Stict = Readonly<<1,
        ListVal = Stict << 1,
        Scope = ListVal << 1,
    };
    typedef QPair<QVariant, QString> ValuePair;
public:
    ParaLimitAbs();
    virtual~ParaLimitAbs() {}

    QString GetId()const;
    void SetId(const QString &id);
    QString GetName()const;
    bool IsScope()const;
    bool IsReadOnly()const;
    bool IsStrict()const;
    bool IsList()const;
    int GetShowType()const;

    QStringList GetDescribes()const;
    bool IsInScope(const QVariant &val)const;
    void ParseContent(const QDomElement &e);
    void SetBiggest(const QVariant &val);
    QVariant GetBiggest()const;
    void SetLeast(const QVariant &v);
    QVariant Getleast()const;
    virtual int GetType()const = 0;
    QString GetTypeName()const;
    QString GetTip()const;
    QString GetUint(const QVariant &v)const;
    int GetValueIndex(const QVariant &v)const;
public:
    QString ValueToString(const QVariant &val)const;
    QVariant ValueFromString(const QString &str)const;
    static QString TypeName(int tp);
    static QVariant ValueFromString(const QString &val, int tp);
    static QString ValueString(const QVariant &val);
protected:
    void AddValue(const QVariant &val, const QString &describe = QString());
    void setShowType(int tp);
    void parseShowType(const QString &s);
    bool parseList(const QDomElement &e);

    void SetName(const QString &str);
    void SetScope(bool b);
    void SetReadOnly(bool b);
    void SetStrict(bool b);
    void SetList(bool b);
    void initOpts();
protected:
    uint32_t                m_stat;
    QString                 m_id;
    QString                 m_name;
    QString                 m_desc;
    QString                 m_uint;
    ParamOptsModel          *m_vCanValues = nullptr;
    //QList<ValuePair>        m_vCanValues;
};

template<class T>
class ParameterLimit : public ParaLimitAbs {
public:
    ParameterLimit() : ParaLimitAbs(){ }
    int GetType()const override
    {
        return qMetaTypeId<T>();
    }
};
typedef ParameterLimit<float> ParameterFloat;
typedef ParameterLimit<long> ParameterI32;
typedef ParameterLimit<uint32_t> ParameterU32;
typedef ParameterLimit<short> ParameterI16;
typedef ParameterLimit<unsigned short> ParameterU16;
typedef ParameterLimit<int8_t> ParameterI8;
typedef ParameterLimit<uint8_t> ParameterU8;
#endif // __PARAMETER_LIMIT_H__
