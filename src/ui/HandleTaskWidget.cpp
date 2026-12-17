#include "ui/HandleTaskWidget.h"

#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QVariantAnimation>

HandleTaskWidget::HandleTaskWidget(QWidget* parent)
    : TaskWidget(parent)
{
    setFixedSize(560, 420);
}

double HandleTaskWidget::handleX(int index) const
{
    const double firstX = (width() - (HANDLE_COUNT - 1) * SPACING) / 2.0;

    return firstX + index * SPACING;
}

double HandleTaskWidget::handleY(int index) const
{
    return index == PLAYER_HANDLE ? m_playerY : TRACK_BOTTOM;
}

bool HandleTaskWidget::isDown(int index) const
{
    return index != PLAYER_HANDLE || m_completed;
}

QRectF HandleTaskWidget::gripRect(int index) const
{
    return QRectF(handleX(index) - 50, handleY(index) - 17, 100, 34);
}

void HandleTaskWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    drawBackground(painter);
    drawTitle(painter);

    for (int i = 0; i < HANDLE_COUNT; ++i)
    {
        drawHandle(painter, i);
    }

    drawStatus(painter);
}

void HandleTaskWidget::drawBackground(QPainter& painter) const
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

void HandleTaskWidget::drawTitle(QPainter& painter) const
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
        tr("RUČICE")
    );

    font.setPixelSize(16);
    font.setBold(false);

    painter.setFont(font);
    painter.setPen(QColor("#ABBACC"));

    painter.drawText(
        QRect(0, 58, width(), 30),
        Qt::AlignCenter,
        tr("Klikni na ručicu koja nije spuštena.")
    );

    painter.restore();
}

void HandleTaskWidget::drawHandle(QPainter& painter, int index) const
{
    painter.save();

    const double x = handleX(index);
    const double y = handleY(index);
    const bool down = isDown(index);

    // Lampica iznad rucice
    painter.setPen(QPen(QColor("#111820"), 2));
    painter.setBrush(down ? QColor("#42E88D") : QColor("#EF4444"));
    painter.drawEllipse(QPointF(x, 106), 8, 8);

    // Zleb po kom rucica klizi
    painter.setPen(QPen(QColor("#101820"), 3));
    painter.setBrush(QColor("#111820"));
    painter.drawRoundedRect(
        QRectF(x - 13, TRACK_TOP - 20, 26, TRACK_BOTTOM - TRACK_TOP + 40),
        13,
        13
    );

    // Sipka od vrha zleba do drske
    painter.setPen(
        QPen(QColor("#94A3B8"), 10, Qt::SolidLine, Qt::RoundCap)
    );
    painter.drawLine(QPointF(x, TRACK_TOP - 8), QPointF(x, y));

    // Drska
    const QRectF grip = gripRect(index);

    QLinearGradient gradient(grip.topLeft(), grip.bottomLeft());

    gradient.setColorAt(0.0, QColor("#F87171"));
    gradient.setColorAt(1.0, QColor("#B91C1C"));

    painter.setPen(
        QPen(down ? QColor("#42E88D") : QColor("#111827"), 4)
    );
    painter.setBrush(gradient);
    painter.drawRoundedRect(grip, 12, 12);

    painter.restore();
}

void HandleTaskWidget::drawStatus(QPainter& painter) const
{
    if (!m_completed)
        return;

    painter.save();

    QFont font = painter.font();

    font.setPixelSize(20);
    font.setBold(true);

    painter.setFont(font);
    painter.setPen(QColor("#42E88D"));

    painter.drawText(
        QRect(0, 360, width(), 35),
        Qt::AlignCenter,
        tr("Gotovo!")
    );

    painter.restore();
}

void HandleTaskWidget::mousePressEvent(QMouseEvent* event)
{
    if (m_clicked || event->button() != Qt::LeftButton)
        return;

    if (gripRect(PLAYER_HANDLE).contains(event->pos()))
    {
        dropHandle();
    }
}

void HandleTaskWidget::dropHandle()
{
    m_clicked = true;

    auto* animation = new QVariantAnimation(this);

    animation->setDuration(DROP_DURATION);
    animation->setStartValue(TRACK_TOP);
    animation->setEndValue(TRACK_BOTTOM);
    animation->setEasingCurve(QEasingCurve::InQuad);

    connect(animation, &QVariantAnimation::valueChanged,
            this, [this](const QVariant& value) {
        m_playerY = value.toDouble();
        update();
    });

    connect(animation, &QVariantAnimation::finished,
            this, &HandleTaskWidget::complete);

    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void HandleTaskWidget::complete()
{
    m_playerY = TRACK_BOTTOM;
    m_completed = true;

    update();

    emit solved();
}
