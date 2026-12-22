#include "ui/HandleTaskWidget.h"

#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QRandomGenerator>
#include <QVariantAnimation>

HandleTaskWidget::HandleTaskWidget(QWidget* parent)
    : TaskWidget(parent)
{
    setFixedSize(560, 420);

    for (int i = 0; i < HANDLE_COUNT; ++i)
    {
        m_y[i] = TRACK_TOP;
        m_down[i] = false;
        m_moving[i] = false;
    }

    // Nasumicno spusti START_DOWN razlicitih rucica
    int placed = 0;

    while (placed < START_DOWN)
    {
        const int index = QRandomGenerator::global()->bounded(HANDLE_COUNT);

        if (!m_down[index])
        {
            m_down[index] = true;
            m_y[index] = TRACK_BOTTOM;
            ++placed;
        }
    }
}

double HandleTaskWidget::handleX(int index) const
{
    const double firstX = (width() - (HANDLE_COUNT - 1) * SPACING) / 2.0;

    return firstX + index * SPACING;
}

bool HandleTaskWidget::isSettledDown(int index) const
{
    return m_down[index] && !m_moving[index];
}

int HandleTaskWidget::settledDownCount() const
{
    int count = 0;

    for (int i = 0; i < HANDLE_COUNT; ++i)
    {
        if (isSettledDown(i))
            ++count;
    }

    return count;
}

QRectF HandleTaskWidget::gripRect(int index) const
{
    return QRectF(
        handleX(index) - GRIP_WIDTH / 2.0,
        m_y[index] - GRIP_HEIGHT / 2.0,
        GRIP_WIDTH,
        GRIP_HEIGHT
    );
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
        tr("Spusti sve ručice. Klik spušta ili podiže ručicu.")
    );

    painter.restore();
}

void HandleTaskWidget::drawHandle(QPainter& painter, int index) const
{
    painter.save();

    const double x = handleX(index);
    const double y = m_y[index];
    const bool down = isSettledDown(index);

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
    painter.save();

    QFont font = painter.font();

    font.setPixelSize(20);
    font.setBold(true);

    painter.setFont(font);

    if (m_completed)
    {
        painter.setPen(QColor("#42E88D"));

        painter.drawText(
            QRect(0, 360, width(), 35),
            Qt::AlignCenter,
            tr("Gotovo!")
        );
    }
    else
    {
        painter.setPen(QColor("#ABBACC"));

        painter.drawText(
            QRect(0, 360, width(), 35),
            Qt::AlignCenter,
            tr("Spušteno: %1 / %2").arg(settledDownCount()).arg(HANDLE_COUNT)
        );
    }

    painter.restore();
}

void HandleTaskWidget::mousePressEvent(QMouseEvent* event)
{
    if (m_completed || event->button() != Qt::LeftButton)
        return;

    for (int i = 0; i < HANDLE_COUNT; ++i)
    {
        if (!m_moving[i] && gripRect(i).contains(event->pos()))
        {
            moveHandle(i);
            return;
        }
    }
}

void HandleTaskWidget::moveHandle(int index)
{
    m_moving[index] = true;
    m_down[index] = !m_down[index];

    const double target = m_down[index] ? TRACK_BOTTOM : TRACK_TOP;

    auto* animation = new QVariantAnimation(this);

    animation->setDuration(MOVE_DURATION);
    animation->setStartValue(m_y[index]);
    animation->setEndValue(target);
    animation->setEasingCurve(
        m_down[index] ? QEasingCurve::InQuad : QEasingCurve::OutQuad
    );

    connect(animation, &QVariantAnimation::valueChanged,
            this, [this, index](const QVariant& value) {
        m_y[index] = value.toDouble();
        update();
    });

    connect(animation, &QVariantAnimation::finished,
            this, [this, index, target]() {
        m_y[index] = target;
        m_moving[index] = false;
        update();
        checkSolved();
    });

    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void HandleTaskWidget::checkSolved()
{
    if (m_completed || settledDownCount() < HANDLE_COUNT)
        return;

    m_completed = true;

    update();

    emit solved();
}
