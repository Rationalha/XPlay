#ifndef XDEMUX_H
#define XDEMUX_H

#include <QObject>
#include <iostream>
#include <mutex>
#include "Common.h"

using namespace std;

//struct AVFormatContext;
//struct AVPacket;
//struct AVCodecParameters;

class XDemux : public QObject
{
    Q_OBJECT

public:

    explicit XDemux(QObject *parent = nullptr);
    virtual bool Open(const char* url);
    //读取一个packet: 需要调用者释放内存(对象内存与数据内存)
    virtual AVPacket *Read();

    //复制视频参数数据: 调用方需要释放内存 avcodec_parameters_free();
    virtual AVCodecParameters *CopyVideoParameters();

    //复制音频参数数据: 调用方需要释放内存 avcodec_parameters_free();
    virtual AVCodecParameters *CopyAudioParameters();
    //跳转到 pos*totaltime的位置，pos为0.0~1.0的数值
    virtual bool Seek(double pos);
    virtual void Clear();
    virtual void Close();
    //判断包类型
    StreamType GetType(int index){
        if(m_videoStream==index)
            return StreamType::Video;
         else if(m_audioStream==index)
            return StreamType::Audio;
        return StreamType::None;
    }
    inline int GetWidth(){return m_width;}
    inline int GetHeight(){return m_height;}
private:
    AVFormatContext* m_ic{nullptr};
    std::mutex  m_lock;
    int  m_videoStream;
    int  m_audioStream;
    int  m_width;
    int  m_height;
    int  m_totaltime;
};

#endif // XDEMUX_H
