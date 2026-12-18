#ifndef VENTMAPDIALOG_H
#define VENTMAPDIALOG_H


#include <QDialog>

class ClientController;
class QGraphicsScene;
class QGraphicsView;


class VentMapDialog : public QDialog
{
    Q_OBJECT;

public:
    explicit VentMapDialog(ClientController* controller,QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;


private:
    void addRoomButtons();

    ClientController* m_controller;
    QGraphicsScene* m_scene;
    QGraphicsView* m_view;
};

#endif // VENTMAPDIALOG_H
