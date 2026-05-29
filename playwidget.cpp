#include "playwidget.h"
#include "ui_playwidget.h"
#include <QThread>
PlayWidget::PlayWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PlayWidget)
{
    ui->setupUi(this);
}

PlayWidget::~PlayWidget()
{
    delete ui;
}

void PlayWidget::init(int width, int height)
{
    //初始化视频
    ui->openGLWidget->init(width,height);
    //初始化音频
    m_audioFmt=new QAudioFormat();
    m_audioFmt->setByteOrder(QAudioFormat::LittleEndian);
    m_audioFmt->setChannelCount(2);
    m_audioFmt->setCodec("audio/pcm");
    m_audioFmt->setSampleRate(44100);
    m_audioFmt->setSampleSize(16);
    m_audioFmt->setSampleType(QAudioFormat::UnSignedInt);
    m_audioOut=new QAudioOutput(*m_audioFmt);
    m_audioIO=m_audioOut->start();
    m_period=m_audioOut->periodSize();
}

void PlayWidget::playVideo(QSharedPointer<YUVFrame> yuv)
{
    ui->openGLWidget->play(yuv);
}

void PlayWidget::playAudio(QByteArray pcm)
{
    if(!m_audioIO)
        return;
    while(true){
        if(m_audioOut->bytesFree()<m_period){ //播放设备未读完，缓存空闲空间不足
            QThread::msleep(1);
            continue;
        }
        auto temp=pcm.mid(0,m_period);
        m_audioIO->write(temp,temp.size());
        pcm.remove(0,m_period);
        if(pcm.size()==0) break;
    }
}
