#include "AudioWorker.h"
#include <QTextToSpeech>
#include <QTimer>
#include <QThread>
#include <QVoice>
#include <QVector>
#include <QCoreApplication>

static QString sStrNum;

static QString voidName(const QVoice &v)
{
    return v.name() + QCoreApplication::translate("AudioWorker", ":")
        + QVoice::ageName(v.age()) + QCoreApplication::translate("AudioWorker", ":")
        + QVoice::genderName(v.gender());
}
/*****************************************************************************
* AudioWorker
*****************************************************************************/
AudioWorker::AudioWorker(QObject *parent) : QObject(parent)
,m_tts(new QTextToSpeech)
{
    auto strLs = m_tts->availableEngines();
    strLs.clear();
    for (auto &itr : m_tts->availableVoices())strLs << itr.name();
    auto speed = m_tts->rate();
    sStrNum = tr("0123456789");//"0一二三四五六七八九"
    if(m_tts)
    {
        connect(m_tts, &QTextToSpeech::stateChanged, this, [=](QTextToSpeech::State state) {onStateChanged(state); });
        connect(m_tts, &QTextToSpeech::voiceChanged, this, &AudioWorker::voiceChanged);
        connect(m_tts, &QTextToSpeech::rateChanged, this, &AudioWorker::rateChanged);
        connect(m_tts, &QTextToSpeech::pitchChanged, this, &AudioWorker::pitchChanged);
    }

    connect(this, &AudioWorker::begingSay, this, &AudioWorker::onPrcsSayQue);
}

AudioWorker::~AudioWorker()
{
    m_tts->stop();
    QThread::msleep(50);
    delete m_tts;
}

void AudioWorker::say(const QString &value, const QStringList &param)
{
    emit begingSay(value, param);
}

int AudioWorker::countVoiceQue()
{
    return m_queAudioLoop.size();
}

int AudioWorker::GetVoiceIndex() const
{
    return GetVoices().indexOf(GetVoice());
}

QStringList AudioWorker::GetVoices() const
{
    static QStringList strLs;
    if (strLs.isEmpty())
    {
        for (auto &itr : m_tts->availableVoices())
        {
            strLs << voidName(itr);
        }
    }
    return strLs;
}

QString AudioWorker::GetVoice() const
{
    auto ret = m_tts ? voidName(m_tts->voice()) : QString();
    return ret;
}

void AudioWorker::SetVoice(const QString &str)
{
    if (!m_tts)
        return;

    for (auto &itr : m_tts->availableVoices())
    {
        if (voidName(itr) == str)
        {
            m_tts->setVoice(itr);
            break;
        }
    }
}

double AudioWorker::GetRate() const
{
    return m_tts ? m_tts->rate() : 0;
}

void AudioWorker::SetRate(double v)
{
    if (m_tts)
        m_tts->setRate(v);
}

double AudioWorker::GetPitch() const
{
    return m_tts ? m_tts->pitch() : 0;
}

void AudioWorker::SetPitch(double v)
{
    if (m_tts)
        m_tts->setPitch(v);
}

void AudioWorker::onStateChanged(int state)
{
	switch (state)
	{
	case QTextToSpeech::Ready:
		_speak();
		break;
	case QTextToSpeech::Paused:
		_wait();
		break;
	default:
		break;
	}
}

void AudioWorker::onPrcsSayQue(const QString &value, const QStringList &params)
{
    _addAudioItem(value, params);
    _speak();
}

void AudioWorker::onTimer()
{
	if (m_tts)
		m_tts->resume();
}

AudioWorker::AudioItem *AudioWorker::_getAudioItem(const QString &value)
{
    for (AudioItem &item : m_queAudioLoop)
    {
        if (item.first == value)
            return &item;
    }

    return NULL;
}

void AudioWorker::_addAudioItem(const QString &key, const QStringList &params)
{
    if (params.count() == 0)
    {
        if (!m_queAudioMed.contains(key))
            m_queAudioMed.append(key);
        return;
    }

    if (AudioItem *item = _getAudioItem(key))
        item->second = params;
    else
        m_queAudioLoop.append(AudioItem(key, params));
}

void AudioWorker::_speak()
{
    if (m_tts && m_tts->state() == QTextToSpeech::Ready)
    {
        QString strSpeak;
        if (m_queAudioMed.count() > 0)
        {
            strSpeak = _genSpeakString(m_queAudioMed.takeFirst());
        }
        else if(m_queAudioLoop.count()>0)
        {
            AudioItem item = m_queAudioLoop.takeFirst();
            strSpeak = _genSpeakString(item.first);
            for (const QString &itr : item.second)
            {
                strSpeak = strSpeak.arg(_genSpeakString(itr, true));
            }
        }
        if (!strSpeak.isEmpty())
        {
            QTimer::singleShot(200, this, [=] {
                m_tts->blockSignals(true);
                m_tts->stop();
                m_tts->blockSignals(false);
                m_tts->say(strSpeak);
            });
        }
    }
}

void AudioWorker::_wait()
{
	m_queAudioLoop.clear();
	m_queAudioMed.clear();
	QTimer::singleShot(20000, this, &AudioWorker::onTimer);
}

QString AudioWorker::_genSpeakString(const QString &str, bool bParam)
{
    QString ret = str;
    if (bParam)
    {
        if (str.front() == '+')
            ret.remove(0, 1);
        if (str.front() == '-')
            ret.replace(0, 1, tr("negative"));	//"负"
        int idx = ret.indexOf(".");
        if (idx>0)
        {
            ret.replace(idx, 1, tr("dot"));		//"点"
            for (int i = idx + 1; i < ret.length(); ++i)
            {
                QChar c = ret.at(i);
                if (c >= '0' &&  c <= '9')
                    ret.replace(i, 1, sStrNum.at(c.toLatin1() - '0'));
                else
                    break;
            }
        }
    }
    else
    {
        int idx = str.indexOf('-');
        int count = 1;
        if (idx > 0 && idx+1<str.length())
        {
            if (str.at(idx+1) == '-')
                count = 2;

            if (str.left(idx).lastIndexOf(QRegExp("\\d")) + 1 == idx && str.mid(idx + count).indexOf(QRegExp("\\d")) == 0)
                ret.replace(idx, count, tr("To"));//"至"
        }
        ret.replace(tr("magic correct 1"), tr("magic correct 2"));//校磁;较磁
        ret.replace("\r\n", "");
    }

    return ret;
}

