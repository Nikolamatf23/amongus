#ifndef MINIMAPDIALOG_H
#define MINIMAPDIALOG_H

#include <QDialog>
#include <QHash>

class ClientController;
class QGraphicsEllipseItem;
class QGraphicsScene;
class QGraphicsView;
class Player;

class MiniMapDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MiniMapDialog(ClientController* controller,
                           QWidget* parent = nullptr);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void showEvent(QShowEvent* event) override;


private:
    void refreshMarkers();
    void drawTasks(const Player& player);

    ClientController* m_controller;

    QGraphicsScene* m_scene;
    QGraphicsView* m_view;

    QGraphicsEllipseItem* m_playerMarker;

    QHash<int, QGraphicsEllipseItem*> m_taskMarkers;
};

#endif // MINIMAPDIALOG_H