#include "drawarea.h"

DrawArea::DrawArea(QWidget *parent)
    : QOpenGLWidget(parent)
{
    public : 
        DrawArea(QWidget *parent = nullptr);
        void paintEvent(QPaintEvent *event) override;
        void mouseDoubleClickEvent(QMouseEvent *event) override;
        void animate();

    private : 
        float x=0,y=0;
        QTimer *timer;
    
}