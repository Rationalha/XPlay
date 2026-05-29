#include "xdecode.h"
#include "GlobalInstance.h"

#define PrintDecode(X) (emit GI->printInfo(X))

XDecode::XDecode(QObject *parent) :
    QObject(parent)
{
}

//注意需要释放param的内存空间
bool XDecode::Open(AVCodecParameters *params)
{
    if(!params)
        return false;
    const char * name=avcodec_get_name(params->codec_id);
    QString codecName=QString::fromUtf8(name);
    AVCodec* codec=avcodec_find_decoder(params->codec_id);
    if(!codec){
        avcodec_parameters_free(&params);
        return false;
    }
    m_lock.lock();
    m_ctx=avcodec_alloc_context3(codec);
    if(!m_ctx){
        avcodec_parameters_free(&params);
        m_lock.unlock();
        return false;
    }
    int ret=avcodec_parameters_to_context(m_ctx,params);
    avcodec_parameters_free(&params);
    if(ret<0){
        avcodec_free_context(&m_ctx);
        m_lock.unlock();
        return false;
    }
    m_ctx->thread_count=8;

    ret=avcodec_open2(m_ctx,0,0);
    if(ret!=0){
        avcodec_free_context(&m_ctx);
        m_lock.unlock();
        char errbuf[1024];
        av_strerror(ret,errbuf,1024);
        QByteArray mesg(errbuf);
        PrintDecode(mesg);
        return false;
    }
    m_lock.unlock();

    PrintDecode(u8"打开解码器: "+codecName);
    return true;
}

void XDecode::Close()
{
    m_lock.lock();
    if(m_ctx){
        avcodec_close(m_ctx);
        avcodec_free_context(&m_ctx);
    }
    m_lock.unlock();
    PrintDecode(u8"关闭解码器");
}

void XDecode::Clear()
{
    m_lock.lock();
    //清理解码器缓冲里面的数据
    if(m_ctx){
        avcodec_flush_buffers(m_ctx);
    }
    m_lock.unlock();
    PrintDecode(u8"清空解码器");
}
//注意需要释放pkt的内存空间
bool XDecode::Send(AVPacket *pkt)
{
    if(!pkt||pkt->size<=0||!pkt->data)
        return false;
    m_lock.lock();
    if(!m_ctx){
        av_packet_free(&pkt);
        m_lock.unlock();
        return false;
    }
    int ret=avcodec_send_packet(m_ctx,pkt);
    av_packet_free(&pkt);
    m_lock.unlock();
    if(ret!=0){
        return false;
    }
    return true;
}

AVFrame *XDecode::Recv()
{
    m_lock.lock();
    if(!m_ctx){
        m_lock.unlock();
        return nullptr;
    }
    AVFrame* frame=av_frame_alloc();
    int ret=avcodec_receive_frame(m_ctx,frame);
    m_lock.unlock();
    if(ret!=0){
       av_frame_free(&frame);
       return nullptr;
    }
    return frame;
}
