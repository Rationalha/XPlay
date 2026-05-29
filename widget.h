#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "xdemux.h"
#include "xdecode.h"
#include "playwidget.h"
#include "playthread.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void onPlayYuvFrame(QSharedPointer<YUVFrame> data);
    void onPlayPcmFrame(QByteArray data);
    void onMesgHandle(QString mesg);

    void on_btn_file_clicked();

    void on_btn_url_clicked();

private:
    Ui::Widget *ui;
    PlayWidget*   m_playForm{nullptr};
    PlayThread*   m_playThread{nullptr};
};
#endif // WIDGET_H
