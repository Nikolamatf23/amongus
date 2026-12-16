#ifndef WIRETASKWIDGET_H
#define WIRETASKWIDGET_H

#include "ui/TaskWidget.h"
#include <QColor>
#include <QPointF>
#include <QVector>

class QPainter;

class WireTaskWidget : public TaskWidget
{
    Q_OBJECT;

public:
    explicit WireTaskWidget(int wireCount,QWidget* parent=nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QPointF leftEnd(int i) const;
    QPointF rightEnd(int i) const;
    bool allConnected() const;

    static bool near(const QPointF& a,const QPointF& b);
    static void drawPlug(QPainter& p,const QPointF& c,const QColor& color);
    static void drawWire(QPainter& p,const QPointF& a,const QPointF& b,const QColor& color);

    inline static const QVector<QColor> m_wireColors = {
        QColor(220, 40, 40),     // crvena
        QColor(40, 90, 230),     // plava
        QColor(240, 220, 40),    // zuta
        QColor(230, 60, 200)     // roze
    };

    inline static const float PLUG_WIDTH=28.0;
    inline static const float PLUG_HEIGHT=14.0;
    inline static const float PLUG_TOP_OFFSET=50.0;
    inline static const float PLUG_STEP=65.0;
    inline static const float PLUG_RIGHT_OFFSET=50.0;
    inline static const float WIRE_WIDTH=10;


    int m_wireCount;
    QVector<int> m_order;
    QVector<bool> m_connected;
    int m_dragging =-1;
    QPointF m_mouse;
    bool m_solved = false;
};

#endif // WIRETASKWIDGET_H
