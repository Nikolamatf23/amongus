#ifndef HANDLETASKWIDGET_H
#define HANDLETASKWIDGET_H

#include "ui/TaskWidget.h"

#include <QRectF>

class QPainter;
class QMouseEvent;
class QPaintEvent;

// Pet rucica: na pocetku su dve (nasumicno izabrane) spustene.
// Klik na rucicu je spusta ako je gore, a podize ako je dole.
// Task je resen kada su sve rucice spustene.
class HandleTaskWidget : public TaskWidget
{
    Q_OBJECT

public:
    explicit HandleTaskWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;

private:
    static constexpr int HANDLE_COUNT = 5;

    // Koliko rucica je spusteno na pocetku
    static constexpr int START_DOWN = 2;

    static constexpr double SPACING = 100.0;
    static constexpr double GRIP_WIDTH = 80.0;
    static constexpr double GRIP_HEIGHT = 34.0;
    static constexpr double TRACK_TOP = 145.0;
    static constexpr double TRACK_BOTTOM = 305.0;

    // Koliko traje pomeranje rucice (ms)
    static constexpr int MOVE_DURATION = 250;

    // Trenutna visina svake rucice (menja se tokom animacije)
    double m_y[HANDLE_COUNT] = {};

    // Da li je rucica spustena (ili se upravo spusta)
    bool m_down[HANDLE_COUNT] = {};

    // Rucica se upravo pomera, klik na nju se ignorise
    bool m_moving[HANDLE_COUNT] = {};

    bool m_completed = false;

    double handleX(int index) const;

    bool isSettledDown(int index) const;

    int settledDownCount() const;

    QRectF gripRect(int index) const;

    void drawBackground(QPainter& painter) const;

    void drawTitle(QPainter& painter) const;

    void drawHandle(QPainter& painter, int index) const;

    void drawStatus(QPainter& painter) const;

    void moveHandle(int index);

    void checkSolved();
};

#endif // HANDLETASKWIDGET_H
