#include "ui/FuelTaskWidget.h"

#include <QProgressBar>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

FuelTaskWidget::FuelTaskWidget(QWidget* parent)
    : TaskWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    auto* fuelLevel = new QProgressBar(this);
    auto* fillButton = new QPushButton(tr("Sipaj gorivo"), this);
    auto* fillTimer = new QTimer(this);

    fuelLevel->setRange(0, 100);
    fuelLevel->setValue(0);
    fillTimer->setInterval(50);
    layout->addWidget(fuelLevel);
    layout->addWidget(fillButton);

    connect(fillButton, &QPushButton::pressed, this, [fillTimer]() {
        fillTimer->start();
    });
    connect(fillButton, &QPushButton::released, fillTimer, &QTimer::stop);
    connect(fillTimer, &QTimer::timeout, this, [this, fuelLevel, fillButton, fillTimer]() {
        const int nextLevel = qMin(fuelLevel->value() + 2, fuelLevel->maximum());
        fuelLevel->setValue(nextLevel);
        if (nextLevel == fuelLevel->maximum()) {
            fillTimer->stop();
            fillButton->setText(tr("Rezervoar pun!"));
            fillButton->setEnabled(false);
            emit solved();
        }
    });
}
