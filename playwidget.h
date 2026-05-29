#ifndef PLAYWIDGET_H
#define PLAYWIDGET_H

#include <QWidget>
#include <QAudioFormat>
#include <QAudioOutput>
#include <QIODevice>
#include "Common.h"

namespace Ui {
class PlayWidget;
}

class PlayWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PlayWidget(QWidget *parent = nullptr);
    ~PlayWidget();
    void init(int width,int height);
public slots:
    void playVideo(QSharedPointer<YUVFrame> yuv);
    void playAudio(QByteArray pcm);
private:
    Ui::PlayWidget *ui;
    QAudioFormat*  m_audioFmt{nullptr};
    QAudioOutput*  m_audioOut{nullptr};
    QIODevice*     m_audioIO{nullptr};
    int   m_period{0};
};

#endif // PLAYWIDGET_H
