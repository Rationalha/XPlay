#include "playthread.h"
#include "GlobalInstance.h"

#define Print(X) (emit GI->printInfo(X))

PlayThread::PlayThread(QObject *parent) :
    QThread(parent)
{
    m_demux=new XDemux();
    m_videodecode=new XDecode();
    m_audiodecode=new XDecode();
}

bool PlayThread::play(QString url)
{
    if(!m_demux->Open(url.toUtf8())){
        Print(u8" Demux打开失败");
        return false;
    }
    if(!m_videodecode->Open(m_demux->CopyVideoParameters()))
    {
        Print(u8" Video Decoder打开失败");
        return false;
    }

    if(!m_audiodecode->Open(m_demux->CopyAudioParameters()))
    {
        Print(u8" Audio Decoder打开失败");
        return false;
    }
    m_start=true;
    return true;
}

void PlayThread::run()
{
    while (true) {
        if(!m_start){
            QThread::msleep(1);
            continue;
        }
        AVPacket* pkt=m_demux->Read();
        if(!pkt){
            Print(u8"播放完成");
            break;
        }
        switch (m_demux->GetType(pkt->stream_index)) {
        case StreamType::Audio:
            if(!m_audiodecode->Send(pkt)){
                Print(u8"音频解码失败");
                break;
            }
            while(true){
                AVFrame* frame=m_audiodecode->Recv();
                if(!frame)
                    break;
                resample(frame); //重采样
                auto nb_sample=QString::number(frame->nb_samples);
                Print("nb_sample: "+ nb_sample);
                av_frame_free(&frame);
            }
            break;
        case StreamType::Video:
            if(!m_videodecode->Send(pkt)){
                Print(u8"视频解码失败");
                break;
            }
            while(true){
                AVFrame* frame=m_videodecode->Recv();
                if(!frame)
                    break;
                QString linesize=QString::number(frame->linesize[0]);
                Print("linesize: "+linesize);

                QSharedPointer<YUVFrame> yuv=QSharedPointer<YUVFrame>::create();
                auto w=frame->width;
                auto h=frame->height;
                yuv->width=w;
                yuv->height=h;
                yuv->y=QByteArray((const char*)frame->data[0],w*h);
                yuv->u=QByteArray((const char*)frame->data[1],w*h/4);
                yuv->v=QByteArray((const char*)frame->data[2],w*h/4);
                emit GI->showYuvFrame(yuv);
                av_frame_free(&frame);
            }
            break;
        default:break;
        }
        QThread::msleep(200);
    }
}

void PlayThread::resample(AVFrame* frame)
{
    if(!m_swr){
        m_swr=swr_alloc();
        m_swr=swr_alloc_set_opts(m_swr,
                                 av_get_default_channel_layout(2),
                                 AV_SAMPLE_FMT_S16,frame->sample_rate,
                                 frame->channel_layout,(AVSampleFormat)frame->format,frame->sample_rate,0,0);
        swr_init(m_swr);
    }

    int size=frame->nb_samples*2*2;
    uint8_t* data[1]={0};
    uint8_t  *pcm=new uint8_t[size];
    data[0]=pcm;
    swr_convert(m_swr,data,frame->nb_samples,
               (const uint8_t **)frame->data,frame->nb_samples);

    QByteArray  audio;
    audio.resize(size);
    memcpy(audio.data(),pcm,size);
    emit  GI->playPcmFrame(audio);
}




