#ifndef OPENGLPLAYER_H
#define OPENGLPLAYER_H

#include <QObject>
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include "Common.h"

class OpenGLPlayer: public QOpenGLWidget,protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT
public:
    OpenGLPlayer(QWidget* parent=nullptr);
    void init(int width,int height);
    void play(QSharedPointer<YUVFrame> yuv);
protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w,int h) override;
private:
    QOpenGLShaderProgram*   m_program{nullptr};
    GLuint   m_vao{0};
    GLuint   m_vbo[2]={0};
    GLuint   m_textures[3];
    GLuint   m_uniforms[3];
    int      m_width{0},m_height{0};
    uint8_t  *m_yuv[3];
};

#endif // OPENGLPLAYER_H
