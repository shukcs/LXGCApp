#ifndef AUDIOWORKER_H
#define AUDIOWORKER_H
#include <QObject>

class AudioWorker : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList voices READ GetVoices CONSTANT)
    Q_PROPERTY(int voiceIndex READ GetVoiceIndex NOTIFY voiceChanged)
    Q_PROPERTY(QString voice READ GetVoice WRITE SetVoice NOTIFY voiceChanged)
    Q_PROPERTY(double rate READ GetRate WRITE SetRate NOTIFY rateChanged)
    Q_PROPERTY(double pitch READ GetPitch WRITE SetPitch NOTIFY pitchChanged)
    typedef QPair<QString, QStringList> AudioItem;
public:
    explicit AudioWorker(QObject *parent = nullptr);
    ~AudioWorker();

    void say(const QString &value, const QStringList &param);
    int countVoiceQue();
protected:
    int GetVoiceIndex()const;
    QStringList GetVoices()const;
    QString GetVoice()const;
    void SetVoice(const QString &name);
    double GetRate()const;
    void SetRate(double v);
    double GetPitch()const;
    void SetPitch(double v);
signals:
    void voiceChanged();
    void rateChanged();
    void pitchChanged();
private:
signals:
    void begingSay(const QString &value, const QStringList &param);
private:
    void onStateChanged(int state);
    void onPrcsSayQue(const QString &value, const QStringList &param);
	void onTimer();

    AudioItem *_getAudioItem(const QString &value);
    void _addAudioItem(const QString &value, const QStringList &param);
    void _speak();
	void _wait();
    QString _genSpeakString(const QString &str, bool bParam=false);
private:
    class QTextToSpeech       *m_tts;///tts不要在主线程外执行
    QList<AudioItem>    m_queAudioLoop;
    QStringList         m_queAudioMed;
};

#endif // AUDIOWORKER_H
