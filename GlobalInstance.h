#ifndef GLOBALINSTANCE_H
#define GLOBALINSTANCE_H

#include <QObject>
#include "Common.h"
#define GI GlobalInstance::instance()

class GlobalInstance: public QObject
{
    Q_OBJECT
signals:
    void  printInfo(QString info);
    void  showYuvFrame(QSharedPointer<YUVFrame> data);
    void  playPcmFrame(QByteArray data);
public:
    static GlobalInstance* instance(){
        static GlobalInstance* self=new GlobalInstance();
        return self;
    }
protected:
    GlobalInstance(){}
};

#endif // GLOBALINSTANCE_H
