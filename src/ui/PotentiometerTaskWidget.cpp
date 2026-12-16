#include "ui/PotentiometerTaskWidget.h"

#include <QPainter>
#include <QMouseEvent>
#include <QRandomGenerator>
#include <QLineF>
#include <QRadialGradient>
#include <QtMath>

#include <algorithm>
#include <cmath>

PotentiometerTaskWidget::PotentiometerTaskWidget(
    int dialCount,
    QWidget* parent
)
    : TaskWidget(parent)
    , m_dials(dialCount)
{
    setFixedSize(
        static_cast<int>(dialCount * SPACING + 90),
        420
    );

    initializeDials();
}

void PotentiometerTaskWidget::initializeDials()
{
    auto* random = QRandomGenerator::global();

    for (auto& dial : m_dials)
    {
        dial.targetAngle = random->bounded(360);

        // Da nam potenciometar ne bude odmah blizu cilja
        do
        {
            dial.currentAngle = random->bounded(360);
        }
        while (
            angleDifference(
                dial.currentAngle,
                dial.targetAngle
            ) < 40.0
        );

        dial.calibrated = false;
    }
}

QPointF PotentiometerTaskWidget::dialCenter(int index) const
{
    double totalSpacing = (m_dials.size() - 1) * SPACING;

    double firstX = (width() - totalSpacing) / 2.0;

    return QPointF(
        firstX + index * SPACING,
        height() / 2.0
    );
}

double PotentiometerTaskWidget::calculateAngle(
    const QPointF& center,
    const QPointF& mousePosition
) const
{
    double dx = mousePosition.x() - center.x();
    double dy = mousePosition.y() - center.y();

    // Hocemo da nam 0 stepeni bude gore, kao na satu
    double angle = qRadiansToDegrees(std::atan2(dx, -dy));

    if (angle < 0.0)
    {
        angle += 360.0;
    }

    return angle;
}

double PotentiometerTaskWidget::angleDifference(
    double angle1,
    double angle2
) const
{
    double difference = std::abs(angle1 - angle2);

    // Izmedju 358 i 2 stepena razlika je samo 4
    return std::min(difference, 360.0 - difference);
}

void PotentiometerTaskWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    drawBackground(painter);
    drawTitle(painter);

    for (int i = 0; i < m_dials.size(); ++i)
    {
        drawDial(painter, i);
    }

    drawStatus(painter);
}

void PotentiometerTaskWidget::drawBackground(
    QPainter& painter
) const
{
    painter.save();

    painter.setPen(QPen(QColor("#718096"), 4));
    painter.setBrush(QColor("#202B38"));

    painter.drawRoundedRect(
        QRectF(rect()).adjusted(3, 3, -3, -3),
        18,
        18
    );

    painter.restore();
}

void PotentiometerTaskWidget::drawTitle(
    QPainter& painter
) const
{
    painter.save();

    QFont font = painter.font();

    font.setPixelSize(28);
    font.setBold(true);

    painter.setFont(font);
    painter.setPen(Qt::white);

    painter.drawText(
        QRect(0, 20, width(), 40),
        Qt::AlignCenter,
        tr("CALIBRATE POWER")
    );

    font.setPixelSize(16);
    font.setBold(false);

    painter.setFont(font);
    painter.setPen(QColor("#ABBACC"));

    painter.drawText(
        QRect(0, 62, width(), 30),
        Qt::AlignCenter,
        tr("Rotate each dial to match the yellow target.")
    );

    painter.restore();
}

void PotentiometerTaskWidget::drawDial(
    QPainter& painter,
    int index
) const
{
    painter.save();

    const auto& dial = m_dials[index];

    const QColor green("#42E88D");
    const QColor yellow("#FFD43B");
    const QColor white("#F5F5F5");

    // Da nam (0,0) bude centar potenciometra
    painter.translate(dialCenter(index));

    // Spoljasnji okvir
    painter.setPen(QPen(QColor("#101820"), 4));
    painter.setBrush(QColor("#455565"));

    painter.drawEllipse(
        QPointF(0, 0),
        RADIUS + 10,
        RADIUS + 10
    );

    // Crtice na svakih 10 stepeni, svaka treca je veca
    painter.save();

    for (int angle = 0; angle < 360; angle += 10)
    {
        if (angle % 30 == 0)
        {
            painter.setPen(QPen(QColor("#CBD5E1"), 3));
            painter.drawLine(0, -77, 0, -88);
        }
        else
        {
            painter.setPen(QPen(QColor("#94A3B8"), 1));
            painter.drawLine(0, -81, 0, -88);
        }

        painter.rotate(10);
    }

    painter.restore();

    // Oznaka koju igrac treba da pogodi
    painter.save();

    painter.rotate(dial.targetAngle);

    painter.setPen(
        QPen(
            dial.calibrated ? green : yellow,
            7,
            Qt::SolidLine,
            Qt::RoundCap
        )
    );

    painter.drawLine(0, -70, 0, -93);

    painter.restore();

    // Sencenje potenciometra
    QRadialGradient gradient(QPointF(-15, -20), 90);

    gradient.setColorAt(0.0, QColor("#8192A5"));
    gradient.setColorAt(0.7, QColor("#405063"));
    gradient.setColorAt(1.0, QColor("#1B2633"));

    painter.setBrush(gradient);

    QColor borderColor("#111827");

    if (dial.calibrated)
    {
        borderColor = green;
    }
    else if (index == m_activeDial)
    {
        borderColor = QColor("#38BDF8");
    }

    painter.setPen(QPen(borderColor, 4));

    painter.drawEllipse(
        QPointF(0, 0),
        RADIUS,
        RADIUS
    );

    painter.setPen(QPen(QColor("#18212A"), 3));
    painter.setBrush(QColor("#293746"));

    painter.drawEllipse(QPointF(0, 0), 43, 43);

    // Kazaljka
    painter.save();

    painter.rotate(dial.currentAngle);

    painter.setPen(
        QPen(
            dial.calibrated ? green : white,
            7,
            Qt::SolidLine,
            Qt::RoundCap
        )
    );

    painter.drawLine(0, -13, 0, -56);

    painter.restore();

    // Sraf u sredini
    painter.setPen(QPen(QColor("#8797A8"), 2));
    painter.setBrush(QColor("#111820"));

    painter.drawEllipse(QPointF(0, 0), 10, 10);

    QFont font = painter.font();

    font.setPixelSize(15);
    font.setBold(true);

    painter.setFont(font);
    painter.setPen(dial.calibrated ? green : white);

    painter.drawText(
        QRectF(-90, 100, 180, 24),
        Qt::AlignCenter,
        tr("CHANNEL %1").arg(index + 1)
    );

    // Lampica ispod potenciometra
    painter.setPen(QPen(QColor("#111820"), 2));

    painter.setBrush(
        dial.calibrated ? green : QColor("#EF4444")
    );

    painter.drawEllipse(QPointF(0, 135), 7, 7);

    painter.restore();
}

void PotentiometerTaskWidget::drawStatus(
    QPainter& painter
) const
{
    painter.save();

    int calibratedCount = 0;

    for (const auto& dial : m_dials)
    {
        if (dial.calibrated)
        {
            ++calibratedCount;
        }
    }

    QFont font = painter.font();

    font.setPixelSize(20);
    font.setBold(true);

    painter.setFont(font);

    if (m_completed)
    {
        painter.setPen(QColor("#42E88D"));

        painter.drawText(
            QRect(0, 365, width(), 35),
            Qt::AlignCenter,
            tr("TASK COMPLETED!")
        );
    }
    else
    {
        painter.setPen(Qt::white);

        painter.drawText(
            QRect(0, 365, width(), 35),
            Qt::AlignCenter,
            tr("Calibrated: %1 / %2")
                .arg(calibratedCount)
                .arg(m_dials.size())
        );
    }

    painter.restore();
}

void PotentiometerTaskWidget::mousePressEvent(
    QMouseEvent* event
)
{
    if (m_completed)
        return;

    if (event->button() != Qt::LeftButton)
        return;

    const QPointF mouse = event->pos();

    for (int i = 0; i < m_dials.size(); ++i)
    {
        if (m_dials[i].calibrated)
            continue;

        const QPointF center = dialCenter(i);

        double distance = QLineF(center, mouse).length();

        // Proveravamo da li smo kliknuli unutar kruga
        if (distance <= RADIUS)
        {
            m_activeDial = i;

            updateDial(mouse);
            update();

            return;
        }
    }
}

void PotentiometerTaskWidget::mouseMoveEvent(
    QMouseEvent* event
)
{
    if (m_activeDial == -1)
        return;

    if (!(event->buttons() & Qt::LeftButton))
        return;

    updateDial(event->pos());
}

void PotentiometerTaskWidget::mouseReleaseEvent(
    QMouseEvent* event
)
{
    if (event->button() == Qt::LeftButton)
    {
        m_activeDial = -1;
        update();
    }
}

void PotentiometerTaskWidget::updateDial(
    const QPointF& mousePosition
)
{
    if (m_activeDial == -1 || m_completed)
        return;

    auto& dial = m_dials[m_activeDial];

    const QPointF center = dialCenter(m_activeDial);

    // Da kazaljka ne skace kada mis predje preko centra
    if (QLineF(center, mousePosition).length() < 8.0)
        return;

    dial.currentAngle = calculateAngle(
        center,
        mousePosition
    );

    double difference = angleDifference(
        dial.currentAngle,
        dial.targetAngle
    );

    // Zakljucavamo potenciometar kada pogodimo cilj
    if (difference <= TOLERANCE)
    {
        dial.currentAngle = dial.targetAngle;
        dial.calibrated = true;
        m_activeDial = -1;
    }

    update();

    checkCompletion();
}

void PotentiometerTaskWidget::checkCompletion()
{
    if (m_completed)
        return;

    for (const auto& dial : m_dials)
    {
        if (!dial.calibrated)
            return;
    }

    m_completed = true;

    update();

    emit solved();
}