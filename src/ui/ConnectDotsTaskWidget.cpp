#include "ui/ConnectDotsTaskWidget.h"

#include <QPainter>
#include <QMouseEvent>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QPen>

ConnectDotsTaskWidget::ConnectDotsTaskWidget(QWidget* parent)
    : TaskWidget(parent)
{
    setFixedSize(560, 460);
    setWindowTitle(tr("Connect the Dots"));

    // Raspored tacaka koji formira sazvezdje.
    m_dots = {
        {120, 180},
        {205, 95},
        {310, 115},
        {405, 190},
        {355, 300},
        {225, 340},
        {125, 285}
    };

    m_colors = {
        QColor(90, 190, 255),
        QColor(120, 220, 255),
        QColor(170, 150, 255),
        QColor(100, 200, 255),
        QColor(150, 230, 255),
        QColor(120, 170, 255),
        QColor(90, 210, 255)
    };

    setCursor(Qt::CrossCursor);
}

QPointF ConnectDotsTaskWidget::dotPosition(int index) const
{
    return m_dots[index];
}

bool ConnectDotsTaskWidget::nearDot(
    const QPointF& position,
    int index
) const
{
    return QLineF(position, dotPosition(index)).length()
           <= HIT_RADIUS;
}

void ConnectDotsTaskWidget::drawBackground(QPainter& p) const
{
    QLinearGradient background(0, 0, width(), height());

    background.setColorAt(0.0, QColor(8, 14, 35));
    background.setColorAt(0.5, QColor(15, 24, 55));
    background.setColorAt(1.0, QColor(5, 10, 27));

    p.fillRect(rect(), background);

    // Diskretna mreza.
    p.setPen(QPen(QColor(100, 160, 255, 20), 1));

    for (int x = 0; x < width(); x += 30) {
        p.drawLine(x, 0, x, height());
    }

    for (int y = 0; y < height(); y += 30) {
        p.drawLine(0, y, width(), y);
    }

    // Sitne zvezde.
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(180, 210, 255, 100));

    const QVector<QPointF> stars = {
        {40, 80}, {75, 340}, {180, 40},
        {290, 60}, {490, 90}, {510, 260},
        {460, 390}, {55, 410}, {280, 400}
    };

    for (const QPointF& star : stars) {
        p.drawEllipse(star, 2, 2);
    }

    // Okvir.
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(80, 150, 230, 100), 2));

    p.drawRoundedRect(
        rect().adjusted(5, 5, -5, -5),
        15, 15
    );
}

void ConnectDotsTaskWidget::drawConnections(QPainter& p) const
{
    if (m_connectedCount < 2) {
        return;
    }

    // Svetleca linija izmedju povezanih tacaka.
    for (int i = 0; i < m_connectedCount - 1; ++i) {

        const QPointF a = dotPosition(i);
        const QPointF b = dotPosition(i + 1);

        p.setPen(QPen(
            QColor(40, 180, 255, 45),
            14,
            Qt::SolidLine,
            Qt::RoundCap
        ));

        p.drawLine(a, b);

        p.setPen(QPen(
            QColor(90, 210, 255),
            3,
            Qt::SolidLine,
            Qt::RoundCap
        ));

        p.drawLine(a, b);
    }
}

void ConnectDotsTaskWidget::drawDots(QPainter& p) const
{
    for (int i = 0; i < DOT_COUNT; ++i) {

        const QPointF center = dotPosition(i);
        const QColor color = m_colors[i];

        // Svetleci oreol.
        QRadialGradient glow(center, 40);

        glow.setColorAt(0.0, QColor(
            color.red(),
            color.green(),
            color.blue(),
            100
        ));

        glow.setColorAt(1.0, QColor(
            color.red(),
            color.green(),
            color.blue(),
            0
        ));

        p.setPen(Qt::NoPen);
        p.setBrush(glow);
        p.drawEllipse(center, 40, 40);

        // Spoljni prsten.
        p.setPen(QPen(color, 2));
        p.setBrush(QColor(20, 45, 80));

        p.drawEllipse(
            center,
            DOT_RADIUS,
            DOT_RADIUS
        );

        // Svetlo jezgro.
        p.setPen(Qt::NoPen);
        p.setBrush(color.lighter(150));

        p.drawEllipse(center, 7, 7);

        // Broj tacke.
        QFont font = p.font();
        font.setBold(true);
        font.setPointSize(10);

        p.setFont(font);
        p.setPen(Qt::white);

        p.drawText(
            QRectF(
                center.x() - 10,
                center.y() - 10,
                20,
                20
            ),
            Qt::AlignCenter,
            QString::number(i + 1)
        );
    }
}

void ConnectDotsTaskWidget::drawProgress(QPainter& p) const
{
    const int total = DOT_COUNT - 1;

    const int completed = qMax(0, m_connectedCount - 1);

    // Naslov.
    QFont font = p.font();
    font.setBold(true);
    font.setPointSize(18);

    p.setFont(font);
    p.setPen(QColor(220, 235, 255));

    p.drawText(
        QRect(0, 20, width(), 35),
        Qt::AlignCenter,
        QStringLiteral("CONNECT THE DOTS")
    );

    // Opis.
    font.setPointSize(10);
    font.setBold(false);

    p.setFont(font);
    p.setPen(QColor(150, 185, 225));

    p.drawText(
        QRect(0, 55, width(), 25),
        Qt::AlignCenter,
        m_solved
            ? QStringLiteral("Sazvezdje je formirano!")
            : QStringLiteral("Povezi tacke redom od 1 do 7")
    );

    // Traka napretka.
    const QRectF bar(130, 405, 300, 9);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(30, 50, 80));

    p.drawRoundedRect(bar, 5, 5);

    if (completed > 0) {

        QRectF fill = bar;
        fill.setWidth(bar.width() * completed / total);

        QLinearGradient gradient(
            fill.topLeft(),
            fill.topRight()
        );

        gradient.setColorAt(0.0, QColor(60, 150, 255));
        gradient.setColorAt(1.0, QColor(100, 240, 255));

        p.setBrush(gradient);
        p.drawRoundedRect(fill, 5, 5);
    }

    font.setPointSize(10);
    p.setFont(font);
    p.setPen(QColor(160, 195, 235));

    p.drawText(
        QRect(0, 420, width(), 20),
        Qt::AlignCenter,
        QString("%1 / %2").arg(completed).arg(total)
    );
}

void ConnectDotsTaskWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing);

    drawBackground(p);
    drawConnections(p);
    drawDots(p);
    drawProgress(p);

    if (m_solved) {

        QFont font = p.font();
        font.setBold(true);
        font.setPointSize(15);

        p.setFont(font);
        p.setPen(QColor(100, 255, 180));

        p.drawText(
            QRect(0, 365, width(), 25),
            Qt::AlignCenter,
            QStringLiteral("TASK COMPLETED")
        );
    }
}

void ConnectDotsTaskWidget::mousePressEvent(QMouseEvent* event)
{
    if (m_solved || event->button() != Qt::LeftButton) {
        return;
    }

    const int expectedDot = m_connectedCount;

    if (expectedDot >= DOT_COUNT) {
        return;
    }

    if (!nearDot(event->position(), expectedDot)) {
        return;
    }

    ++m_connectedCount;

    update();

    if (m_connectedCount == DOT_COUNT) {
        m_solved = true;

        setCursor(Qt::ArrowCursor);

        update();

        emit solved();
    }
}