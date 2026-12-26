#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "DrawArea.h"

MainWindow* mainWindow = nullptr;


Parser parser;
bool parseSuccess = false;


MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    xmin(-8.),
    xmax(8.),
    ui(new Ui::MainWindow)
{
    mainWindow = this;
    ui->setupUi(this);
    showCoordinates(
        ui->drawArea->xmin,
        ui->drawArea->xmax,
        ui->drawArea->ymin,
        ui->drawArea->ymax
    );
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_xmin_editingFinished()
{
    bool ok;
    double x =
        ui->xmin->text().toDouble(&ok);
    if (ok) {
        xmin = x;
    }
}

void MainWindow::on_xmax_editingFinished()
{
    bool ok;
    double x =
        ui->xmax->text().toDouble(&ok);
    if (ok) {
        xmax = x;
    }
}

void MainWindow::on_ymin_editingFinished()
{
    bool ok;
    double y =
        ui->ymin->text().toDouble(&ok);
    if (ok) {
        ymin = y;
    }
}

void MainWindow::showCoordinates(
    double x0, double x1,
    double y0, double y1
) {
    ui->xmin->setText(QString::number(x0));
    ui->xmax->setText(QString::number(x1));
    ui->ymin->setText(QString::number(y0));
    ui->ymax->setText(QString::number(y1));
    xmin = x0; xmax = x1;
    ymin = y0; ymax = y1;
}

void MainWindow::on_drawButton_clicked()
{
    QString txtFunc = ui->lineEdit->text();
    QByteArray txt = txtFunc.toUtf8();
    std::string ftxt = (const char*) txt.data();
    parser.setText(ftxt);
    bool success = parser.parse();
    if(success){
        ui->ParsRes->setText("OK");
        parseSuccess= true;
    }else{
        ui->ParsRes->setText("Error");
        parseSuccess=false;
    }


    ui->drawArea->onDraw();
}

void MainWindow::on_clearButton_clicked()
{
    ui->labelFunc->clear();
    ui->ParsRes->setText("");
    parseSuccess = false;
    ui->drawArea->onClear();
}

void MainWindow::on_lineEdit_returnPressed()
{
    on_drawButton_clicked();
}
