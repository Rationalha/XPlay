#include "openglplayer.h"

#define vPos 3
#define tPos 4

const char* vertexShaderSrc=R"glsl(#version 330 core
                                    in  vec4   vPos;
                                    in  vec2   tPos;
                                    out vec2   Pos;
                                    void main(){
                                        gl_Position=vPos;
                                        Pos=tPos;
                                    })glsl";

const char* textureShaderSrc=R"glsl(#version 330 core
                                    in vec2   Pos;
                                    uniform sampler2D  yuv_y;
                                    uniform sampler2D  yuv_u;
                                    uniform sampler2D  yuv_v;
                                    out vec4 fragcolor;
                                    void main(){
                                        vec3 yuv;
                                        vec3 rgb;
                                        yuv.x=texture(yuv_y,Pos).r;
                                        yuv.y=texture(yuv_u,Pos).r-0.5;
                                        yuv.z=texture(yuv_v,Pos).r-0.5;
                                        rgb=mat3(1.0, 1.0, 1.0,
                                                0.0,-0.344,1.772,
                                                1.402,-0.714,0.0)*yuv;
                                        fragcolor=vec4(rgb,1.0);
                                    })glsl";
const float vertex[]={
                    1.0f,-1.0f,
                   -1.0f,-1.0f,
                    1.0f, 1.0f,
                   -1.0f, 1.0f
                };
const float texture[]={
                    1.0f,1.0f,
                    0.0f,1.0f,
                    1.0f,0.0f,
                    0.0f,0.0f
                };
OpenGLPlayer::OpenGLPlayer(QWidget* parent):
    QOpenGLWidget(parent)
{
}

void OpenGLPlayer::init(int width, int height)
{
    makeCurrent(); //对于inititulizeGL,paintGL,resizeGL外的自定义函数，必须加上该句opengl上下文才能生效
    m_width=width;
    m_height=height;

    m_program=new QOpenGLShaderProgram();
    m_program->addShaderFromSourceCode(QOpenGLShader::Vertex,vertexShaderSrc);
    m_program->addShaderFromSourceCode(QOpenGLShader::Fragment,textureShaderSrc);
    m_program->bindAttributeLocation("vPos",vPos);
    m_program->bindAttributeLocation("tPos",tPos);
    m_program->link();
    m_program->bind();

    glGenVertexArrays(1,&m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(2,m_vbo);

    glBindBuffer(GL_ARRAY_BUFFER,m_vbo[0]);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertex),vertex,GL_STATIC_DRAW);
    glVertexAttribPointer(vPos,2,GL_FLOAT,GL_FALSE,0,0);
    glEnableVertexAttribArray(vPos);

    glBindBuffer(GL_ARRAY_BUFFER,m_vbo[1]);
    glBufferData(GL_ARRAY_BUFFER,sizeof(texture),texture,GL_STATIC_DRAW);
    glVertexAttribPointer(tPos,2,GL_FLOAT,GL_FALSE,0,0);
    glEnableVertexAttribArray(tPos);

    glGenTextures(3,m_textures);

    glBindTexture(GL_TEXTURE_2D,m_textures[0]);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RED,width,height,0,GL_RED,GL_UNSIGNED_BYTE,0);

    glBindTexture(GL_TEXTURE_2D,m_textures[1]);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RED,width/2,height/2,0,GL_RED,GL_UNSIGNED_BYTE,0);

    glBindTexture(GL_TEXTURE_2D,m_textures[2]);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RED,width/2,height/2,0,GL_RED,GL_UNSIGNED_BYTE,0);

    m_uniforms[0]=m_program->uniformLocation("yuv_y");
    glUniform1i(m_uniforms[0],0);

    m_uniforms[1]=m_program->uniformLocation("yuv_u");
    glUniform1i(m_uniforms[1],1);

    m_uniforms[2]=m_program->uniformLocation("yuv_v");
    glUniform1i(m_uniforms[2],2);

    m_yuv[0]=new uint8_t[ width * height];    //Y数据
    m_yuv[1]=new uint8_t[ width * height/4];  //U数据
    m_yuv[2]=new uint8_t[ width * height/4];  //V数据
    doneCurrent();
}

void OpenGLPlayer::play(QSharedPointer<YUVFrame> yuv)
{
    memcpy(m_yuv[0],yuv->y.constData(),yuv->y.size());
    memcpy(m_yuv[1],yuv->u.constData(),yuv->u.size());
    memcpy(m_yuv[2],yuv->v.constData(),yuv->v.size());
    update();
}

void OpenGLPlayer::initializeGL()
{
    initializeOpenGLFunctions(); //加载OPENGL函数指针
}

void OpenGLPlayer::paintGL()
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,m_textures[0]);
    glTexSubImage2D(GL_TEXTURE_2D,0,0,0,
                    m_width,m_height,GL_RED,GL_UNSIGNED_BYTE,m_yuv[0]);

    glActiveTexture(GL_TEXTURE0+1);
    glBindTexture(GL_TEXTURE_2D,m_textures[1]);
    glTexSubImage2D(GL_TEXTURE_2D,0,0,0,
                    m_width/2,m_height/2,GL_RED,GL_UNSIGNED_BYTE,m_yuv[1]);

    glActiveTexture(GL_TEXTURE0+2);
    glBindTexture(GL_TEXTURE_2D,m_textures[2]);
    glTexSubImage2D(GL_TEXTURE_2D,0,0,0,
                    m_width/2,m_height/2,GL_RED,GL_UNSIGNED_BYTE,m_yuv[2]);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLE_STRIP,0,4);
}

void OpenGLPlayer::resizeGL(int w, int h)
{
}














