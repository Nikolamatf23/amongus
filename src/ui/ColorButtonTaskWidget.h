#ifndef COLORBUTTONTASKWIDGET_H
#define COLORBUTTONTASKWIDGET_H

#include "ui/TaskWidget.h"

#include <QColor>
#include <QPainterPath>
#include <QVariantAnimation>

class QPainter;

// Veliko dugme koje na svaki klik dobija nasumicnu boju.
// Task je resen kada dugme postane zeleno.
class ColorButtonTaskWidget : public TaskWidget
{
    Q_OBJECT

public:
    explicit ColorButtonTaskWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QPainterPath domePath(double height) const;
    void drawBackground(QPainter& p) const;
    void drawBase(QPainter& p) const;
    void drawDome(QPainter& p) const;
    void nextColor();

    QVariantAnimation m_anim;
    double m_depth = 0.0;      // 0 = podignuto, 1 = utonulo
    int m_colorIndex = 0;      // 0 = crvena (pocetna boja)
    int m_clicks = 0;
    bool m_pressed = false;
    bool m_solved = false;
};

#endif // COLORBUTTONTASKWIDGET_H