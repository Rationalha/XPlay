#ifndef XDECODE_H
#define XDECODE_H

#include <QObject>
#include "Common.h"
#include <mutex>

class XDecode : public QObject
{
    Q_OBJECT
public:
    explicit XDecode(QObject *parent = nullptr);
    virtual bool Open(AVCodecParameters* params);
    virtual void Close();
    virtual void Clear();

    virtual bool Send(AVPacket *pkt);
    virtual AVFrame* Recv();

private:
    AVCodecContext* m_ctx{nullptr};
    std::mutex  m_lock;
};

#endif // XDECODE_H
