#include "ui/MiniMapDialog.h"

#include "game/GameState.h"
#include "game/Player.h"
#include "game/Task.h"

#include "network/ClientController.h"

#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QKeyEvent>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QVBoxLayout>
#include <QShowEvent>

MiniMapDialog::MiniMapDialog(ClientController* controller,
                             QWidget* parent)
    : QDialog(parent),
      m_controller(controller),
      m_scene(new QGraphicsScene(this)),
      m_view(new QGraphicsView(m_scene, this))
{
    setWindowTitle(tr("Map"));

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_view, 1);

    m_view->setRenderHints(
        QPainter::Antialiasing |
        QPainter::SmoothPixmapTransform
    );

    m_view->setHorizontalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
    );

    m_view->setVerticalScrollBarPolicy(
        Qt::ScrollBarAlwaysOff
    );

    m_view->setFocusPolicy(Qt::NoFocus);

    // Ucitavanje slike mape
    const QPixmap map(":/map/minimap.png");

    if (map.isNull()) {
        m_view->hide();

        layout->addWidget(
            new QLabel(tr("Map unavailable"), this)
        );
    }
    else {
        auto* mapItem = m_scene->addPixmap(map);
        mapItem->setZValue(-100);
        mapItem->setTransformationMode(Qt::SmoothTransformation);

        // Markeri koriste iste koordinate kao igrac i stanice na serveru.
        mapItem->setScale(2880.0 / map.width());
        m_scene->setSceneRect(mapItem->sceneBoundingRect());
    }

    // Kreiranje markera trenutnog igraca
    m_playerMarker = m_scene->addEllipse(
        -6, -6,
        12, 12,
        QPen(Qt::white, 2),
        QBrush(QColor("#1683ff"))
    );

    // Marker zadrzava istu velicinu pri skaliranju mape
    m_playerMarker->setFlag(
        QGraphicsItem::ItemIgnoresTransformations
    );

    m_playerMarker->setZValue(20);
    m_playerMarker->setToolTip(tr("You"));
    m_playerMarker->hide();

    // Dugme za zatvaranje mape
    auto* closeButton = new QPushButton(
        tr("Close"), this
    );

    layout->addWidget(closeButton);

    connect(closeButton, &QPushButton::clicked,
            this, &QDialog::reject);

    // Osvezavanje markera kada stigne novo stanje igre
    connect(m_controller, &ClientController::stateChanged,
            this, &MiniMapDialog::refreshMarkers);

    // Zatvaranje mape ako se izgubi konekcija
    connect(m_controller, &ClientController::connectionLost,
            this, &QDialog::reject);

    // Zatvaranje mape ako se promeni faza igre
    connect(m_controller, &ClientController::phaseChanged,
            this, [this](GamePhase phase) {
                if (phase != GamePhase::Playing) {
                    reject();
                }
            });

    resize(900, 600);

    refreshMarkers();
}

void MiniMapDialog::refreshMarkers()
{
    const GameState* state = m_controller->state();

    const Player* player =
        state ? state->player(m_controller->myId()) : nullptr;

    if (!player || state->phase() != GamePhase::Playing) {
        reject();
        return;
    }

    // Postavljanje markera igraca
    m_playerMarker->setPos(player->pos());
    m_playerMarker->show();

    // Iscrtavanje neresenih taskova
    drawTasks(*player);
}

void MiniMapDialog::drawTasks(const Player& player)
{
    QHash<int, QGraphicsEllipseItem*> active;

    for (const Task* task : player.tasks()) {

        if (!task || task->isCompleted()) {
            continue;
        }

        // Proveravamo da li marker vec postoji
        auto* marker = m_taskMarkers.take(task->id());

        if (!marker) {

            // Kreiranje zutog markera za task
            marker = m_scene->addEllipse(
                -10, -10,
                20, 20,
                QPen(Qt::black, 2),
                QBrush(Qt::yellow)
            );

            marker->setFlag(
                QGraphicsItem::ItemIgnoresTransformations
            );

            marker->setZValue(10);

            marker->setToolTip(task->name());
        }

        // Postavljanje markera na poziciju taska
        marker->setPos(task->stationPos());

        active.insert(task->id(), marker);
    }

    // Brisanje markera zavrsenih i uklonjenih taskova
    qDeleteAll(m_taskMarkers);

    m_taskMarkers.swap(active);
}

// Prilagodjavanje mape prilikom otvaranja dijaloga, ovo se poziva uvek kada se pozove dialog->open() u onMapClicked
void MiniMapDialog::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);

    m_view->fitInView(
        m_scene->sceneRect(),
        Qt::KeepAspectRatio
    );
}

void MiniMapDialog::resizeEvent(QResizeEvent* event)
{
    QDialog::resizeEvent(event);

    m_view->fitInView(
        m_scene->sceneRect(),
        Qt::KeepAspectRatio
    );
}

void MiniMapDialog::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_M) {

        if (!event->isAutoRepeat()) {
            reject();
        }

        return;
    }

    QDialog::keyPressEvent(event);
}