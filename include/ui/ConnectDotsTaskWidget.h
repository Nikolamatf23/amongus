#ifndef CONNECTDOTSTASKWIDGET_H
#define CONNECTDOTSTASKWIDGET_H

#include "ui/TaskWidget.h"

#include <QPointF>
#include <QVector>
#include <QColor>

class QPainter;
class QMouseEvent;

class ConnectDotsTaskWidget : public TaskWidget
{
    Q_OBJECT

public:
    explicit ConnectDotsTaskWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    QPointF dotPosition(int index) const;

    bool nearDot(const QPointF& position, int index) const;

    void drawBackground(QPainter& p) const;
    void drawConnections(QPainter& p) const;
    void drawDots(QPainter& p) const;
    void drawProgress(QPainter& p) const;

    static constexpr int DOT_COUNT = 7;
    static constexpr double DOT_RADIUS = 17.0;
    static constexpr double HIT_RADIUS = 30.0;

    QVector<QPointF> m_dots;
    QVector<QColor> m_colors;

    int m_connectedCount = 0;

    bool m_solved = false;
};

#endif // CONNECTDOTSTASKWIDGET_H