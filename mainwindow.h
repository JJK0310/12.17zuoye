#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QIcon>
#include "truck.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButtonStart_clicked();
    void on_pushButtonStop_clicked();

private:
    Ui::MainWindow *ui;
    truck *Truck;

    QIcon truckEmptyIcon;
    QIcon truckWithPackageIcon;

    void stepUi();
    void setupImages();
    void updateTruck();
    bool isStopped;
    bool atPostOffice;
};
#endif // MAINWINDOW_H
