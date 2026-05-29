#ifndef PLAYTHREAD_H
#define PLAYTHREAD_H

#include <QThread>
#include <QObject>
#include <QSharedPointer>
#include "xdemux.h"
#include "xdecode.h"
#include "Common.h"

class PlayThread : public QThread
{
    Q_OBJECT
public:
    explicit PlayThread(QObject *parent = nullptr);
    bool play(QString url);
protected:
    void run() override;
    void resample(AVFrame* frame);
private:
    bool m_start{false};
    XDemux*    m_demux{nullptr};
    XDecode*   m_videodecode{nullptr};
    XDecode*   m_audiodecode{nullptr};
    SwrContext* m_swr{nullptr};

};

#endif // PLAYTHREAD_H
