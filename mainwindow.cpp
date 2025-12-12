#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "muParser.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect (ui->pushButton, SIGNAL (clicked()), this, SLOT (plot()));
    connect (ui->suma, SIGNAL (clicked()), this, SLOT (plot_suma()));
    connect (ui->resta, SIGNAL (clicked()), this, SLOT (plot_resta()));
    connect (ui->multiplicacion, SIGNAL (clicked()), this, SLOT (plot_mult()));
    connect (ui->division, SIGNAL (clicked()), this, SLOT (plot_div()));
    connect (ui->area_2, SIGNAL (clicked()), this, SLOT (area()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::plot()
{
    double xmin = ui->xmin->text().toDouble();
    double xmax = ui->xmax->text().toDouble();
    double dx = ui->dx->text().toDouble();

    //busco mi numero de puntos
    int n = int ((xmax-xmin)/dx);
    cant=n;

    //redimensiono los vectores con los numeros de puntos
    x.resize(n);
    y.resize(n);
    y1.resize(n);

    //empiezo con muparser
    parser.DefineVar(L"x",x.data());

    //empiezo a llenar el vector x
    for(int i=0; i<n; i++)
    {
        x[i]=xmin + (double)i*dx;
    }

    //quiero leer la funcion que ingresan f(x)
    QString fx = ui->fx->text();
    parser.SetExpr(fx.toStdWString());
    parser.Eval(y.data(), n);

    //leo g(x)
    QString gx = ui->gx->text();
    parser.SetExpr(gx.toStdWString());
    parser.Eval(y1.data(), n);


    //ahora grafico
    ui->plot->addGraph();
    ui->plot->graph(0)->setData(x,y);
    ui->plot->addGraph();
    ui->plot->graph(1)->setData(x,y1);
    ui->plot->rescaleAxes();
    ui->plot->replot();
    //qDebug() << "grafica plotteada";


}

void MainWindow::plot_suma()
{
    //aca se deberian sumar las dos funciones

    QVector<double> sumay;
    sumay.resize(cant);
    for (int i =0; i<cant;i++)
    {
        sumay[i]=y1[i]+y[i];
    }
    ui->plot->addGraph();
    ui->plot->graph(2)->setData(x,sumay);
    ui->plot->rescaleAxes();
    QPen pen;
    pen.setColor(Qt::red);//ver
    pen.setWidth(2);//verrrr
    ui->plot->graph(2)->setPen(pen);
    ui->plot->replot();
    grafi=1;
    for (int i=0; i<cant; i++)
        sy[i]=sumay[i];

}

void MainWindow::plot_resta()
{
    QVector<double> restay;
    restay.resize(cant);
    for (int i =0; i<cant;i++)
    {
        restay[i]=fabs(y1[i]-y[i]);//me dice fuera de rango sin el valor absoluto
    }
    ui->plot->addGraph();
    ui->plot->graph(3)->setData(x,restay);
    ui->plot->rescaleAxes();
    QPen pen;
    pen.setColor(Qt::blue);//ver
    pen.setWidth(3);//verrrr
    ui->plot->graph(3)->setPen(pen);
    ui->plot->replot();
    grafi=2;
    for (int i=0; i<cant; i++)
        ry[i]=restay[i];

}

void MainWindow::plot_mult()
{
    QVector<double> multy;
    multy.resize(cant);
    for (int i =0; i<cant;i++)
    {
        multy[i]=y1[i]*y[i];
    }
    ui->plot->addGraph();
    ui->plot->graph(4)->setData(x,multy);
    ui->plot->rescaleAxes();
    QPen pen;
    pen.setColor(Qt::green);//ver
    pen.setWidth(4);//verrrr
    ui->plot->graph(4)->setPen(pen);
    ui->plot->replot();
    grafi=3;
    for (int i=0; i<cant; i++)
        my[i]=multy[i];


}

void MainWindow::plot_div()
{
    QVector<double> divy;
    divy.resize(cant);
    for (int i =0; i<cant;i++)
    {
        divy[i]=y1[i]/y[i];
    }
    ui->plot->addGraph();
    ui->plot->graph(5)->setData(x,divy);
    ui->plot->rescaleAxes();
    QPen pen;
    pen.setColor(Qt::red);//ver
    pen.setWidth(5);//verrrr
    ui->plot->graph(5)->setPen(pen);
    ui->plot->replot();
    grafi=4;
    for (int i=0; i<cant; i++)
        dy[i]=divy[i];

}
//PROFE LE JURO QUE ANDABA ALGO HABRE TOCADO CUANDO RESOLVI EL AREA
//para calcular el area voy a usar rectangulos
void MainWindow::area()
{
    double area=0.0;
    double x_izq = ui->x_izq->text().toDouble();
    double x_der = ui->x_der->text().toDouble();

    for (int i = 0; i < (cant - 1); i++)
        {
            double x0 = x[i];      // valor en i
            double x1 = x[i+1];    // valor en i+1

            // Si el tramo [t0, t1] INTERSECTA el intervalo [tmin, tmax]
            // lo sumo a la integral
            if (x1 <= x_der || x0 >= x_izq)
            {
                continue;
            }

            double dx = x1 - x0;

            if (grafi==1)
            {
                double b_h = dx * sy[i];

                area = area + b_h;
            }

            if (grafi==2)
            {
                double b_h = dx * ry[i];

                area = area + b_h;
            }

            if (grafi==3)
            {
                double b_h = dx * my[i];

                area = area + b_h;
            }
            if (grafi==3)
            {
                double b_h = dx * dy[i];

                area = area + b_h;
            }
        }

        qDebug() << "El área es: " << area;
        ui->area->setText(QString::number(area, 'f', 2));
    //qDebug() << "la ultima graf fue" << grafi;
}


