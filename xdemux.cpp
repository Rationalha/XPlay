#include "xdemux.h"
#include <QDebug>
#include "GlobalInstance.h"

#define  PrintDemux(X,Y) (emit GI->printInfo(QString("%1: %2").arg(X).arg(Y)))

//将ffmpeg的时间基转换为double
static double  r2d(AVRational ra){
    return ra.den == 0 ? 0.0 : (double)ra.num/(double)ra.den;
}

XDemux::XDemux(QObject *parent) :
    QObject(parent)
{
    //打印ffmpeg版本
    const char* version=av_version_info();
    cout<<version<<endl;

    static std::mutex lk;
    static bool init=false;
    lk.lock();
    if(!init){ //只需要初始化一次即可
        av_register_all();
        avformat_network_init();
        init=true;
    }
    lk.unlock();
}
/*Des: 打开文件或者网络url, 查询流数据信息*/
bool XDemux::Open(const char *url)
{
    int ret=0;
    AVDictionary* opt=nullptr;

    av_dict_set(&opt,"rtsp_transport","tcp",0);
    av_dict_set(&opt,"max_delay","500",0);

    m_lock.lock();
    ret=avformat_open_input(&m_ic,url,0,&opt);
    if(ret!=0){
        m_lock.unlock();
        char errbuf[1024];
        av_strerror(ret,errbuf,1024);
        QByteArray error(errbuf);
        qDebug()<<"open input failed: "<<error;
        return false;
    }
    avformat_find_stream_info(m_ic,0);

    m_totaltime=m_ic->duration/(AV_TIME_BASE/1000);
    m_videoStream=av_find_best_stream(m_ic,AVMEDIA_TYPE_VIDEO,-1,-1,0,0);
    m_audioStream=av_find_best_stream(m_ic,AVMEDIA_TYPE_AUDIO,-1,-1,0,0);


    AVStream*   vs=m_ic->streams[m_videoStream];
    m_width=vs->codecpar->width;
    m_height=vs->codecpar->height;
    auto format=vs->codecpar->format; //AVPixelFormat,AVSampleFormat
    auto vcodeId=vs->codecpar->codec_id; //AV_CODEC_ID_H264
    PrintDemux(u8"总时长ms",m_totaltime);
    PrintDemux("####################","");
    PrintDemux(u8"视频流",m_videoStream);
    PrintDemux(u8"数据格式",av_get_pix_fmt_name((AVPixelFormat)format));
    PrintDemux(u8"解码器",avcodec_get_name(vcodeId));
    PrintDemux(u8"宽度",m_width);
    PrintDemux(u8"高度",m_height);
    PrintDemux("####################","");
    AVStream* as=m_ic->streams[m_audioStream];
    auto ch=as->codecpar->channels;
    auto acodeId=as->codecpar->codec_id;
    auto sampleRate=as->codecpar->sample_rate;
    m_lock.unlock();

    PrintDemux(u8"音频流",m_audioStream);
    PrintDemux(u8"数据格式",av_get_sample_fmt_name((AVSampleFormat)as->codecpar->format));
    PrintDemux(u8"解码器",avcodec_get_name(acodeId));
    PrintDemux(u8"通道数",ch);
    PrintDemux(u8"采样率",sampleRate);
    PrintDemux("####################","");

    return true;
}

/*读取一个packet的数据返回*/
AVPacket *XDemux::Read()
{
    m_lock.lock();
    if(!m_ic){
        m_lock.unlock();
        return nullptr;
    }
    AVPacket* pkt = av_packet_alloc();
    if(!pkt){
        m_lock.unlock();
        return nullptr;
    }
    int ret=av_read_frame(m_ic,pkt);
    if(ret!=0){
        m_lock.unlock();
        av_packet_free(&pkt);
        return nullptr;
    }
    //pts转换为毫秒 = pts * time_base * 1000;
    pkt->pts=pkt->pts*(r2d(m_ic->streams[pkt->stream_index]->time_base)*1000);
    pkt->dts=pkt->dts*(r2d(m_ic->streams[pkt->stream_index]->time_base)*1000);

    m_lock.unlock();
    return pkt;
}
//复制视频参数数据: 调用方需要释放内存 avcodec_parameters_free();
AVCodecParameters *XDemux::CopyVideoParameters()
{
    m_lock.lock();
    if(!m_ic){
        m_lock.unlock();
        return nullptr;
    }
    AVCodecParameters* param=avcodec_parameters_alloc();
    avcodec_parameters_copy(param,m_ic->streams[m_videoStream]->codecpar);
    m_lock.unlock();
    return param;
}
//复制音频参数数据: 调用方需要释放内存 avcodec_parameters_free();
AVCodecParameters *XDemux::CopyAudioParameters()
{
    m_lock.lock();
    if(!m_ic){
        m_lock.unlock();
        return nullptr;
    }
    AVCodecParameters* param=avcodec_parameters_alloc();
    avcodec_parameters_copy(param,m_ic->streams[m_audioStream]->codecpar);
    m_lock.unlock();
    return param;
}

//跳转到 pos*totaltime的位置，pos为0.0~1.0的数值
bool XDemux::Seek(double pos)
{
    m_lock.lock();
    if(!m_ic){
        m_lock.unlock();
        return false;
    }
    avformat_flush(m_ic); //当输入为网络时，需要清理缓冲
    long long seekPos=m_ic->streams[m_videoStream]->duration*pos;
    int ret=av_seek_frame(m_ic,m_videoStream,seekPos,AVSEEK_FLAG_BACKWARD|AVSEEK_FLAG_FRAME);
    m_lock.unlock();
    if(ret<0)
        return false;
    return true;
}

void XDemux::Clear()
{
    m_lock.lock();
    if(!m_ic){
        m_lock.unlock();
        return;
    }
    avformat_flush(m_ic);
    m_lock.unlock();
}

void XDemux::Close()
{
    m_lock.lock();
    if(!m_ic){
        m_lock.unlock();
        return;
    }
    avformat_close_input(&m_ic);
    m_totaltime=0;
    m_lock.unlock();
}
