#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "muParser.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

private slots:
    void plot();
    void plot_suma();
    void plot_resta();
    void plot_mult();
    void plot_div();
    void area();


private:
    QVector<double> x;
    QVector<double> y;
    QVector<double> y1;
    QVector<double> sy;
    QVector<double> ry;
    QVector<double> my;
    QVector<double> dy;
    int cant;
    int grafi;
    mu::Parser parser;



};
#endif // MAINWINDOW_H
