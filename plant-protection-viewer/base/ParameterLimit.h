#ifndef __PARAMETER_LIMIT_H__
#define __PARAMETER_LIMIT_H__

#include <QObject>
#include <QVariant>
#include <QString>
#include <QList>
#include <QMetaType>

class QDomElement;
class QAbstractItemModel;
class ParamOptsModel;
///-hsj 26-12-3 Q_GADGET不能在qml中引用指针
class ParaLimitAbs : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool scope READ IsScope CONSTANT)
    Q_PROPERTY(bool list READ IsList CONSTANT)
    Q_PROPERTY(bool readOnly READ IsReadOnly CONSTANT)
    Q_PROPERTY(QString id READ GetId CONSTANT)
    Q_PROPERTY(QString tip READ GetTip CONSTANT)
    Q_PROPERTY(QString detail READ GetTipDetail CONSTANT)
    Q_PROPERTY(QString unitDsc READ GetTypeDsc CONSTANT)
    Q_PROPERTY(QAbstractItemModel *vals READ GetOptions CONSTANT)
public:
    enum ParamStat{
        Normal,
        Base16,
        IPType,
        Readonly = 1<<4,
        ListVal = Readonly << 1,
        Scope = ListVal << 1,
    };
public:
    ParaLimitAbs(QObject *p=nullptr);

    QString GetName()const;
    bool IsScope()const;
    bool IsReadOnly()const;
    bool IsList()const;
    QString GetUint()const;
    QString GetId()const;
    QString GetGroup()const;
    int GetShowType()const;
    int CountOpts()const;

    bool IsInScope(const QVariant &val)const;
    void SetBiggest(const QVariant &val);
    QVariant GetBiggest()const;
    void SetLeast(const QVariant &v);
    QVariant Getleast()const;
    virtual int GetType()const;
    int GetValueIndex(const QVariant &v)const;
    bool SaveOpts(QDomElement &tag)const;
    void setXmlContent(QDomElement &tag, const QDomElement &cust);
    void saveToTs(QDomElement &tag);
public:
    void ParseContent(const QDomElement &e);
    const QString &GetDesc()const;
    QString GetTypeDsc()const;
    QVariant ValueFrom(const QString &str)const;
    static QString TypeName(int tp);
    static QVariant ValueFromString(const QString &val, int tp);
    static QString ValueString(const QVariant &val);
    static QString ShowTypeString(int t);
protected:
    void AddValue(const QVariant &val, const QString &describe, const QString &src=QString());
    QString GetTipDetail()const;
    QString GetTip()const;
    QAbstractItemModel *GetOptions()const;
    void SetScope(bool b);
    void SetReadOnly(bool b);
    void SetList(bool b);
    void setShowType(int tp);
    QString getTranslate(const QString &s);

    void parseShowType(const QString &s);
    bool parseList(const QDomElement &e);
private:
    void _initOpts();
    void _initTsContext(QVector<QString> &src, QVector<QString> &ts);
protected:
    uint32_t                m_stat;
    QString                 m_id;
    QString                 m_name;
    QString                 m_nameSrc;
    QString                 m_desc;
    QString                 m_descSrc;
    QString                 m_uint;
    QString                 m_uintSrc;
    QString                 m_group;
    QString                 m_groupSrc;
    ParamOptsModel          *m_vCanValues = nullptr;
};

template<class T>
class ParameterLimit : public ParaLimitAbs {
public:
    ParameterLimit(QObject *p=nullptr) : ParaLimitAbs(p){ }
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
