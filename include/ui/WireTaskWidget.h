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

private:
    QPointF leftEnd(int i) const;
    QPointF rightEnd(int i) const;
    bool allConnected() const;

    static bool near(const QPointF& a,const QPointF& b);
    static void drawPlug(QPainter& p,const QPointF& c,const QColor& color);
    static void drawWire(QPainter& p,const QPointF& a,const QPointF& b,const QColor& color);
};

#endif // WIRETASKWIDGET_H
