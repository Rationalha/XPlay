#ifndef COMMON_H
#define COMMON_H

#include <QObject>
#include <QSharedPointer>

extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libavutil/pixdesc.h>
    #include <libavutil/samplefmt.h>
    #include <libswresample/swresample.h>
}

#define  _toString(X,Y) QString("%1: %2").arg(X).arg(Y)

struct YUVFrame{
    int width;
    int height;
    QByteArray y;
    QByteArray u;
    QByteArray v;
    void clear(){
        width=0;
        height=0;
        y.clear();
        u.clear();
        v.clear();
    }
    bool isEmpty(){
        return width==0 || height ==0;
    }
    YUVFrame(){}
};

Q_DECLARE_METATYPE(QSharedPointer<YUVFrame>)

enum class StreamType{
    Video,
    Audio,
    None
};

struct MediaInfo{
   int width;           //视频宽
   int height;          //视频高
   int sample_rate;     //音频采样率
   int channel_count;   //音频通道个数
   int sample_size;     //音频样本大小
   QString codec;       //音频解码器
   int byte_order;      //音频字节序
   int sample_type;     //音频样本数据类型
};

#endif // COMMON_H
