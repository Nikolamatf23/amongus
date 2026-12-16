#ifndef POTENTIOMETERTASKWIDGET_H
#define POTENTIOMETERTASKWIDGET_H

#include "ui/TaskWidget.h"

#include <QPointF>
#include <QVector>

class QPainter;
class QMouseEvent;
class QPaintEvent;

class PotentiometerTaskWidget : public TaskWidget
{
    Q_OBJECT

public:
    explicit PotentiometerTaskWidget(
        int dialCount,
        QWidget* parent = nullptr
    );

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;

    void mouseMoveEvent(QMouseEvent* event) override;

    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    struct Potentiometer
    {
        double currentAngle = 0.0;
        double targetAngle = 0.0;
        bool calibrated = false;
    };

    static constexpr double RADIUS = 65.0;
    static constexpr double TOLERANCE = 7.0;
    static constexpr double SPACING = 210.0;

    QVector<Potentiometer> m_dials;

    int m_activeDial = -1;

    bool m_completed = false;

    void initializeDials();

    void drawBackground(QPainter& painter) const;

    void drawTitle(QPainter& painter) const;

    void drawDial(
        QPainter& painter,
        int index
    ) const;

    void drawStatus(QPainter& painter) const;

    QPointF dialCenter(int index) const;

    double calculateAngle(
        const QPointF& center,
        const QPointF& mousePosition
    ) const;

    double angleDifference(
        double angle1,
        double angle2
    ) const;

    void updateDial(const QPointF& mousePosition);

    void checkCompletion();
};

#endif // POTENTIOMETERTASKWIDGET_H