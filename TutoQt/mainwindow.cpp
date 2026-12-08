#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QOpenGLWidget>
#include "drawarea.h"
#include <QVBoxLayout>  

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QObject::connect(ui->pushButton, SIGNAL(clicked()), this, SLOT(onPushButtonclicked()));
    //on associe le signal "clicked()" du bouton identifié "pushButton" dans le fichier mainwindow.ui avec le slot "onPushButtonclicked()" de la classe MainWindow
    
    auto *layout = new QVBoxLayout(ui->centralwidget); // le parent installe le layout
    auto drawing_area = new DrawArea(this);
    layout->addWidget(drawing_area);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onPushButtonclicked()
{
    ui->label->setText("Hello World"); // on modifie le texte identifié "label" dans le fichier mainwindow.ui
}