QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    openglplayer.cpp \
    playthread.cpp \
    playwidget.cpp \
    widget.cpp \
    xdecode.cpp \
    xdemux.cpp

HEADERS += \
    Common.h \
    GlobalInstance.h \
    openglplayer.h \
    playthread.h \
    playwidget.h \
    widget.h \
    xdecode.h \
    xdemux.h

FORMS += \
    playwidget.ui \
    widget.ui

INCLUDEPATH += $$PWD/dependencies/ffmpeg/include

win32 {
    contains(QMAKE_TARGET.arch, x86_64) {
        CONFIG(debug, debug|release) {
            DESTDIR = $$PWD/build/debug/win64/
        } else {
            DESTDIR = $$PWD/build/release/win64/
        }
        LIBS += -L$$PWD/dependencies/ffmpeg/lib/win64 -lavformat -lavcodec -lavutil -lswscale -lswresample
    } else:contains(QMAKE_TARGET.arch, x86) {
        CONFIG(debug, debug|release) {
            DESTDIR = $$PWD/build/debug/win32/
        } else {
            DESTDIR = $$PWD/build/release/win32/
        }
        LIBS += -L$$PWD/dependencies/ffmpeg/lib/win32 -lavformat -lavcodec -lavutil -lswscale -lswresample
    }
} else {
    CONFIG(debug, debug|release) {
        DESTDIR = $$PWD/build/debug/
    } else {
        DESTDIR = $$PWD/build/release/
    }
}
# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
