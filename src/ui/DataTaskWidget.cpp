#include "ui/DataTaskWidget.h"

#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QVariantAnimation>

#include <cmath>

namespace
{
// Font sa slovima iste sirine, kao na ekranu racunara
QFont screenFont(int pixelSize)
{
    QFont font(QStringLiteral("Consolas"));

    font.setStyleHint(QFont::TypeWriter);
    font.setPixelSize(pixelSize);

    return font;
}
}

DataTaskWidget::DataTaskWidget(QWidget* parent)
    : TaskWidget(parent)
{
    setFixedSize(560, 420);
}

QRectF DataTaskWidget::screenRect() const
{
    return QRectF(30, 28, width() - 60, 300);
}

QRectF DataTaskWidget::progressRect() const
{
    return QRectF(70, 222, 340, 26);
}

QRectF DataTaskWidget::buttonRect() const
{
    return QRectF(width() / 2.0 - 90, 348, 180, 48);
}

void DataTaskWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    drawFrame(painter);
    drawScreen(painter);

    // Levo: otvoren folder sa papirima, desno: zatvoren folder
    drawFolder(painter, QRectF(95, 70, 130, 95), true);
    drawFolder(painter, QRectF(355, 80, 120, 85), false);

    drawLabels(painter);
    drawProgress(painter);
    drawButton(painter);
}

void DataTaskWidget::drawFrame(QPainter& painter) const
{
    painter.save();

    // Sivo kuciste tableta
    const QRectF frame = QRectF(rect()).adjusted(3, 3, -3, -3);

    QLinearGradient gradient(frame.topLeft(), frame.bottomLeft());

    gradient.setColorAt(0.0, QColor("#A3A8B0"));
    gradient.setColorAt(0.6, QColor("#7C828C"));
    gradient.setColorAt(1.0, QColor("#4B5058"));

    painter.setPen(QPen(QColor("#111318"), 4));
    painter.setBrush(gradient);
    painter.drawRoundedRect(frame, 24, 24);

    painter.restore();
}

void DataTaskWidget::drawScreen(QPainter& painter) const
{
    painter.save();

    const QRectF screen = screenRect();

    QPainterPath screenPath;
    screenPath.addRoundedRect(screen, 14, 14);

    painter.setPen(QPen(QColor("#1A1D22"), 5));
    painter.setBrush(QColor("#4F6D94"));
    painter.drawPath(screenPath);

    // Kosi odsjaji preko ekrana
    painter.setClipPath(screenPath);
    painter.setPen(QPen(QColor(255, 255, 255, 35), 22));

    for (double x = 40; x < screen.right() + 300; x += 150)
    {
        painter.drawLine(
            QPointF(x, screen.top()),
            QPointF(x - 260, screen.bottom())
        );
    }

    painter.restore();
}

void DataTaskWidget::drawFolder(QPainter& painter, const QRectF& area, bool open) const
{
    painter.save();

    const QColor light("#EED9A8");
    const QColor dark("#C9AA6E");
    const QPen border(QColor("#A88B52"), 3);

    painter.setPen(border);
    painter.setBrush(light);

    // Jezicak i zadnji deo foldera
    painter.drawRoundedRect(
        QRectF(area.left(), area.top(), area.width() * 0.3, area.height() * 0.3),
        8,
        8
    );
    painter.drawRect(
        QRectF(area.left(), area.top() + area.height() * 0.15,
               area.width(), area.height() * 0.85)
    );

    if (open)
    {
        // Dva papira koja vire iz foldera
        painter.setPen(QPen(QColor("#8FA3BF"), 2));
        painter.setBrush(QColor("#E5E9F0"));

        for (int i = 0; i < 2; ++i)
        {
            painter.save();

            painter.translate(area.left() + area.width() * (0.35 + i * 0.25),
                              area.top() + area.height() * 0.2);
            painter.rotate(-35);
            painter.drawRect(QRectF(-25, -30, 50, 60));

            painter.restore();
        }

        // Prednji, nagnuti deo otvorenog foldera
        QPolygonF front;

        front << QPointF(area.left() + area.width() * 0.15, area.top() + area.height() * 0.4)
              << QPointF(area.right() + area.width() * 0.1, area.top() + area.height() * 0.4)
              << QPointF(area.right() - area.width() * 0.05, area.bottom())
              << QPointF(area.left(), area.bottom());

        painter.setPen(border);
        painter.setBrush(dark);
        painter.drawPolygon(front);
    }

    painter.restore();
}

void DataTaskWidget::drawLabels(QPainter& painter) const
{
    painter.save();

    painter.setFont(screenFont(18));
    painter.setPen(QColor("#F1F5F9"));

    painter.drawText(QRect(40, 175, 240, 28), Qt::AlignCenter, tr("Komunikacije"));
    painter.drawText(QRect(300, 175, 230, 28), Qt::AlignCenter, tr("Moj tablet"));

    painter.restore();
}

void DataTaskWidget::drawProgress(QPainter& painter) const
{
    painter.save();

    const QRectF bar = progressRect();

    // Bela traka
    painter.setPen(QPen(QColor("#1A1D22"), 3));
    painter.setBrush(Qt::white);
    painter.drawRoundedRect(bar, 8, 8);

    // Zeleni deo koji se puni
    if (m_progress > 0.0)
    {
        QPainterPath barPath;
        barPath.addRoundedRect(bar.adjusted(2, 2, -2, -2), 6, 6);

        painter.setClipPath(barPath);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#42E88D"));

        QRectF filled = bar.adjusted(2, 2, -2, -2);
        filled.setWidth(filled.width() * m_progress);

        painter.drawRect(filled);
        painter.setClipping(false);
    }

    // Procenat desno od trake
    painter.setFont(screenFont(20));
    painter.setPen(QColor("#F1F5F9"));

    painter.drawText(
        QRectF(bar.right() + 15, bar.top(), 100, bar.height()),
        Qt::AlignLeft | Qt::AlignVCenter,
        QStringLiteral("%1%").arg(static_cast<int>(m_progress * 100))
    );

    // Vreme ispod trake
    QString timeText;

    if (m_completed)
    {
        timeText = tr("Preuzimanje završeno");
    }
    else
    {
        const double secondsTotal = DOWNLOAD_DURATION / 1000.0;
        const int secondsLeft =
            static_cast<int>(std::ceil((1.0 - m_progress) * secondsTotal));

        timeText = m_started
            ? tr("Preostalo vreme: %1s").arg(secondsLeft)
            : tr("Procenjeno vreme: %1s").arg(secondsLeft);
    }

    painter.drawText(
        QRectF(60, 266, 440, 30),
        Qt::AlignLeft | Qt::AlignVCenter,
        timeText
    );

    painter.restore();
}

void DataTaskWidget::drawButton(QPainter& painter) const
{
    painter.save();

    const QRectF button = buttonRect();

    QColor fill("#3B82F6");
    QString text = tr("Download");

    if (m_completed)
    {
        fill = QColor("#22A35A");
        text = tr("Gotovo!");
    }
    else if (m_started)
    {
        fill = QColor("#6B7280");
        text = tr("Preuzimanje...");
    }

    painter.setPen(QPen(QColor("#111318"), 3));
    painter.setBrush(fill);
    painter.drawRoundedRect(button, 12, 12);

    QFont font = painter.font();

    font.setPixelSize(20);
    font.setBold(true);

    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(button, Qt::AlignCenter, text);

    painter.restore();
}

void DataTaskWidget::mousePressEvent(QMouseEvent* event)
{
    if (m_started || event->button() != Qt::LeftButton)
        return;

    if (buttonRect().contains(event->pos()))
    {
        startDownload();
    }
}

void DataTaskWidget::startDownload()
{
    m_started = true;

    auto* animation = new QVariantAnimation(this);

    animation->setDuration(DOWNLOAD_DURATION);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);

    connect(animation, &QVariantAnimation::valueChanged,
            this, [this](const QVariant& value) {
        m_progress = value.toDouble();
        update();
    });

    connect(animation, &QVariantAnimation::finished,
            this, &DataTaskWidget::complete);

    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void DataTaskWidget::complete()
{
    if (m_completed)
        return;

    m_progress = 1.0;
    m_completed = true;

    update();

    emit solved();
}
