#include "widget.h"
#include "ui_widget.h"
#include <QFileDialog>
#include "GlobalInstance.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    qRegisterMetaType<QSharedPointer<YUVFrame>>("QSharedPointer<YUVFrame>");
    connect(GI,&GlobalInstance::printInfo,this,&Widget::onMesgHandle);
    connect(GI,&GlobalInstance::showYuvFrame,this,&Widget::onPlayYuvFrame);
    connect(GI,&GlobalInstance::playPcmFrame,this,&Widget::onPlayPcmFrame);
    m_playThread=new PlayThread();
    m_playThread->start();
}

Widget::~Widget()
{
    delete ui;
}

void Widget::onPlayYuvFrame(QSharedPointer<YUVFrame> data)
{
    if(data.isNull() || data->isEmpty())
       return;
    if(!m_playForm){
        m_playForm=new PlayWidget();
        m_playForm->show();
        m_playForm->init(data->width,data->height);
    }
    m_playForm->playVideo(data);
}

void Widget::onPlayPcmFrame(QByteArray data)
{
    if(!m_playForm) //先有画面再有声音
        return;
    m_playForm->playAudio(data);
}

void Widget::onMesgHandle(QString mesg)
{
    ui->textBrowser->append(mesg);
}


void Widget::on_btn_file_clicked()
{
    QString file=QFileDialog::getOpenFileName(this,u8"打开媒体文件","D:/","*.mp4");
    m_playThread->play(file);
}


void Widget::on_btn_url_clicked()
{
    auto url=ui->lineEdit->text().trimmed();
    if(url.isEmpty()){
        ui->textBrowser->append(u8"url为空,请输入");
        return;
    }
}

