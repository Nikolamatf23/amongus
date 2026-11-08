#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onHost(const QString& name)
{
    Q_UNUSED(name);
}

void MainWindow::onJoin(const QString& name, const QString& ip)
{
    Q_UNUSED(name);
    Q_UNUSED(ip);
}

void MainWindow::onPhaseChanged(GamePhase ph)
{
    Q_UNUSED(ph);
}

void MainWindow::showScreen(QWidget* w)
{
    Q_UNUSED(w);
}
