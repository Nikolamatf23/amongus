#ifndef HANDLETASKWIDGET_H
#define HANDLETASKWIDGET_H

#include "ui/TaskWidget.h"

#include <QRectF>

class QPainter;
class QMouseEvent;
class QPaintEvent;

// Tri rucice: prve dve su vec spustene, a treca se spusta kada igrac klikne na nju.
class HandleTaskWidget : public TaskWidget
{
    Q_OBJECT

public:
    explicit HandleTaskWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;

private:
    static constexpr int HANDLE_COUNT = 3;
    static constexpr int PLAYER_HANDLE = 2;

    static constexpr double SPACING = 160.0;
    static constexpr double TRACK_TOP = 145.0;
    static constexpr double TRACK_BOTTOM = 305.0;

    // Koliko traje spustanje rucice (ms)
    static constexpr int DROP_DURATION = 250;

    // Visina rucice na koju igrac klikce (ostale su uvek na dnu)
    double m_playerY = TRACK_TOP;

    // Igrac je kliknuo, rucica se spusta ili je vec dole
    bool m_clicked = false;

    bool m_completed = false;

    double handleX(int index) const;

    double handleY(int index) const;

    bool isDown(int index) const;

    QRectF gripRect(int index) const;

    void drawBackground(QPainter& painter) const;

    void drawTitle(QPainter& painter) const;

    void drawHandle(QPainter& painter, int index) const;

    void drawStatus(QPainter& painter) const;

    void dropHandle();

    void complete();
};

#endif // HANDLETASKWIDGET_H
