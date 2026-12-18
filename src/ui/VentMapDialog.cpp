#include "ui/VentMapDialog.h"

#include "game/GameMap.h"
#include "game/GameTypes.h"
#include "network/ClientController.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QKeyEvent>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QShowEvent>
#include <QTransform>
#include <QVBoxLayout>

VentMapDialog::VentMapDialog(ClientController* controller,
                             QWidget* parent)
    : QDialog(parent),
    m_controller(controller),
    m_scene(new QGraphicsScene(this)),
    m_view(new QGraphicsView(m_scene, this))
{
    setWindowTitle(tr("Vent"));

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_view, 1);

    m_view->setRenderHints(
        QPainter::Antialiasing |
        QPainter::SmoothPixmapTransform
        );
    m_view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->setFocusPolicy(Qt::NoFocus);

    const QPixmap map(":/map/minimap.png");

    if (map.isNull()) {
        m_view->hide();
        layout->addWidget(new QLabel(tr("Map unavailable"), this));
    }
    else {
        auto* mapItem = m_scene->addPixmap(map);
        mapItem->setZValue(-100);
        mapItem->setTransformationMode(Qt::SmoothTransformation);
        mapItem->setScale(2880.0 / map.width());
        m_scene->setSceneRect(mapItem->sceneBoundingRect());

        addRoomButtons();
    }

    auto* closeButton = new QPushButton(tr("Close"), this);
    layout->addWidget(closeButton);

    connect(closeButton, &QPushButton::clicked,
            this, &QDialog::reject);

    connect(m_controller, &ClientController::connectionLost,
            this, &QDialog::reject);

    connect(m_controller, &ClientController::phaseChanged,
            this, [this](GamePhase phase) {
                if (phase != GamePhase::Playing) {
                    reject();
                }
            });

    resize(900, 600);
}

void VentMapDialog::addRoomButtons()
{
    for (int i = 0; i < GameMap::VENT_ROOMS.size(); ++i) {
        const GameMap::VentRoom& room = GameMap::VENT_ROOMS[i];

        auto* button = new QPushButton(room.name);
        button->setCursor(Qt::PointingHandCursor);
        button->setStyleSheet("font-size: 11px; padding: 2px 6px;");
        button->adjustSize();

        QGraphicsProxyWidget* proxy = m_scene->addWidget(button);
        proxy->setFlag(QGraphicsItem::ItemIgnoresTransformations);
        proxy->setTransform(QTransform::fromTranslate(
            -button->width() / 2.0, -button->height() / 2.0));
        proxy->setPos(room.buttonPos);
        proxy->setZValue(10);

        connect(button, &QPushButton::clicked,
                this, [this, i]() {
                    m_controller->requestVent(i);
                    accept();
                });
    }
}

void VentMapDialog::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    m_view->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
}

void VentMapDialog::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);
    m_view->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
}

void VentMapDialog::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_V) {
        if (!event->isAutoRepeat()) {
            reject();
        }
        return;
    }

    QDialog::keyPressEvent(event);
}