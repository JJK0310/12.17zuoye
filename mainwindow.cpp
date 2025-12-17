#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QGraphicsScene>
#include <QRect>
#include <QCoreApplication>
#include <QThread>
#include <QDebug>
#include <QMessageBox>
#include <QBrush>
#include <QColor>
#include <QGraphicsPixmapItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setupImages();
    Truck = new truck();
    this->isStopped = true;
    this->atPostOffice = true;
}

MainWindow::~MainWindow()
{
    delete ui;
    delete Truck;
}

void MainWindow::setupImages() {
    QGraphicsScene *scene = new QGraphicsScene(this);
    scene->setBackgroundBrush(QBrush(QColor(220, 220, 220)));
    ui->Background->setScene(scene);

    this->truckEmptyIcon = QIcon(":/img/truck_empty.png");
    this->truckWithPackageIcon = QIcon(":/img/truck_with_package.png");

    // Load images and scale them to appropriate sizes
    QPixmap postOfficePixmap(":/img/post_office.png");
    postOfficePixmap = postOfficePixmap.scaled(150, 150, Qt::KeepAspectRatio);

    QPixmap packagePixmap(":/img/package.png");
    packagePixmap = packagePixmap.scaled(100, 100, Qt::KeepAspectRatio);

    // Position the images with proper vertical alignment
    scene->addPixmap(postOfficePixmap)->setPos(10, 250);
    scene->addPixmap(packagePixmap)->setPos(600, 270);

    this->updateTruck();
}

void MainWindow::updateTruck() {
    ui->PushTruck->setIcon(Truck->hasPackage() ? truckWithPackageIcon : truckEmptyIcon);
    ui->PushTruck->setIconSize(QSize(300, 100));
}

void MainWindow::stepUi() {
    QRect oldRect = ui->PushTruck->geometry();
    int windowWidth = this->geometry().width();

    if (atPostOffice) {
        // Moving right to package location
        if(oldRect.x() > windowWidth - 200) {
            atPostOffice = false;
            Truck->setPackageStatus(true);
            oldRect.setX(windowWidth - 200);
            this->updateTruck();
        } else {
            oldRect.setX(oldRect.x() + (int)Truck->getV());
        }
    } else {
        // Moving left back to post office
        if(oldRect.x() < 10) {
            atPostOffice = true;
            Truck->setPackageStatus(false);
            oldRect.setX(10);
            this->updateTruck();
        } else {
            oldRect.setX(oldRect.x() - (int)Truck->getV());
        }
    }

    oldRect.setWidth(120);
    ui->PushTruck->setGeometry(oldRect);
}

void MainWindow::on_pushButtonStart_clicked()
{
    bool ok = true;

    this->Truck->setA(this->ui->lineEditAccel->text().toDouble(&ok));
    if (!ok) {
        QMessageBox::warning(this, "Error", "Please enter a valid number for acceleration!");
        return;
    }

    ok = true;
    this->Truck->setMaxSpeed(this->ui->lineEditMaxSpeed->text().toDouble(&ok));
    if (!ok) {
        QMessageBox::warning(this, "Error", "Please enter a valid number for max speed!");
        return;
    }

    this->isStopped = false;
    this->ui->pushButtonStart->setEnabled(false);
    this->ui->lineEditAccel->setEnabled(false);
    this->ui->lineEditMaxSpeed->setEnabled(false);

    while(!this->isStopped) {
        QCoreApplication::processEvents();
        QThread::currentThread()->msleep(100);
        this->stepUi();
        Truck->step();
        qDebug() << "Speed:" << Truck->getV() << "Package:" << Truck->hasPackage();
    }
}

void MainWindow::on_pushButtonStop_clicked()
{
    this->isStopped = true;
    this->ui->pushButtonStart->setEnabled(true);
    this->ui->lineEditAccel->setEnabled(true);
    this->ui->lineEditMaxSpeed->setEnabled(true);
}
