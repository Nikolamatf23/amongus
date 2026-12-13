#include "ui/ColorButtonTaskWidget.h"

#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QRadialGradient>
#include <QRandomGenerator>
#include <QVector>

namespace
{
constexpr int WIDGET_W = 420;
constexpr int WIDGET_H = 460;

const QPointF CENTER(210.0, 278.0);     // sredina postolja
constexpr double DOME_RX = 92.0;
constexpr double DOME_RY = 64.0;
constexpr double DOME_UP = 40.0;        // visina podignutog dugmeta
constexpr double DOME_TRAVEL = 30.0;    // koliko utone pri kliku

const QVector<QColor> COLORS = {
    QColor(214, 36, 36),     // crvena (pocetna)
    QColor(38, 92, 222),     // plava
    QColor(244, 196, 32),    // zuta
    QColor(150, 66, 208),    // ljubicasta
    QColor(240, 122, 24),    // narandzasta
    QColor(36, 186, 72)      // zelena (cilj)
};
constexpr int GREEN_INDEX = 5;

QRectF ellipseRect(const QPointF& c, double rx, double ry)
{
    return QRectF(c.x() - rx, c.y() - ry, 2 * rx, 2 * ry);
}
}

ColorButtonTaskWidget::ColorButtonTaskWidget(QWidget* parent)
    : TaskWidget(parent)
{
    setFixedSize(WIDGET_W, WIDGET_H);
    setCursor(Qt::PointingHandCursor);

    connect(&m_anim, &QVariantAnimation::valueChanged, this,
            [this](const QVariant& value) {
                m_depth = value.toDouble();
                update();
            });
}

// Oblik "valjka": donja elipsa + bocna strana + gornja elipsa.
QPainterPath ColorButtonTaskWidget::domePath(double height) const
{
    const QPointF top(CENTER.x(), CENTER.y() - height);

    QPainterPath bottomPart;
    bottomPart.addEllipse(ellipseRect(CENTER, DOME_RX, DOME_RY));

    QPainterPath side;
    side.addRect(QRectF(CENTER.x() - DOME_RX, top.y(), 2 * DOME_RX, height));

    QPainterPath topPart;
    topPart.addEllipse(ellipseRect(top, DOME_RX, DOME_RY));

    return bottomPart.united(side).united(topPart);
}

void ColorButtonTaskWidget::drawBackground(QPainter& p) const
{
    QLinearGradient sky(0, 0, 0, height());
    sky.setColorAt(0.0, QColor(16, 26, 52));
    sky.setColorAt(1.0, QColor(8, 12, 26));
    p.fillRect(rect(), sky);

    // mreza kao na milimetarskom papiru
    p.setPen(QPen(QColor(110, 170, 255, 28), 1));
    for (int x = 0; x < width(); x += 24)
        p.drawLine(x, 0, x, height());
    for (int y = 0; y < height(); y += 24)
        p.drawLine(0, y, width(), y);

    // formule o samom zadatku: 5 mogucih boja po kliku
    QFont f = font();
    f.setPointSize(11);
    f.setItalic(true);
    p.setFont(f);
    p.setPen(QColor(150, 195, 255, 120));
    p.drawText(QPointF(18, 138), QStringLiteral("P(zeleno) = 1/5"));
    p.drawText(QPointF(334, 138), QStringLiteral("E[X] = 5"));
    p.drawText(QPointF(22, 412), QStringLiteral("A = πr²"));
    p.drawText(QPointF(344, 412), QStringLiteral("Σpᵢ = 1"));

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(90, 100, 120), 6));
    p.drawRoundedRect(rect().adjusted(3, 3, -3, -3), 14, 14);
}

void ColorButtonTaskWidget::drawBase(QPainter& p) const
{
    const QPointF c = CENTER + QPointF(0, 6);

    // senka
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 110));
    p.drawEllipse(ellipseRect(c + QPointF(0, 14), 140, 100));

    // metalna ploca
    QLinearGradient metal(0, c.y() - 96, 0, c.y() + 96);
    metal.setColorAt(0.0, QColor(190, 198, 212));
    metal.setColorAt(1.0, QColor(84, 92, 108));
    p.setPen(QPen(QColor(20, 22, 30), 3));
    p.setBrush(metal);
    p.drawEllipse(ellipseRect(c, 138, 98));

    // zuto-crni prsten upozorenja
    QPainterPath ring;
    ring.addEllipse(ellipseRect(c, 124, 88));
    QPainterPath hole;
    hole.addEllipse(ellipseRect(c, 106, 75));

    p.save();
    p.setClipPath(ring.subtracted(hole));
    p.fillRect(rect(), QColor(236, 188, 30));
    p.setPen(QPen(QColor(28, 28, 32), 11));
    for (int x = -height(); x < width() + height(); x += 30)
        p.drawLine(x, height(), x + height(), 0);
    p.restore();

    // udubljenje u koje dugme tone
    p.setPen(QPen(QColor(20, 22, 30), 3));
    p.setBrush(QColor(34, 36, 46));
    p.drawEllipse(ellipseRect(c, 106, 75));
}

void ColorButtonTaskWidget::drawDome(QPainter& p) const
{
    const double h = DOME_UP - DOME_TRAVEL * m_depth;
    const QPointF top(CENTER.x(), CENTER.y() - h);
    const QColor color = COLORS[m_colorIndex];

    // sjaj oko dugmeta kada je reseno
    if (m_solved) {
        QRadialGradient glow(top, 190);
        glow.setColorAt(0.35, QColor(60, 255, 120, 120));
        glow.setColorAt(1.0, QColor(60, 255, 120, 0));
        p.setPen(Qt::NoPen);
        p.setBrush(glow);
        p.drawEllipse(top, 190, 190);
    }

    // bocna strana
    QLinearGradient side(CENTER.x() - DOME_RX, 0, CENTER.x() + DOME_RX, 0);
    side.setColorAt(0.0, color.darker(230));
    side.setColorAt(0.4, color.darker(125));
    side.setColorAt(1.0, color.darker(250));
    p.setPen(QPen(QColor(15, 15, 20), 3));
    p.setBrush(side);
    p.drawPath(domePath(h));

    // gornja povrsina
    QRadialGradient face(top + QPointF(-28, -22), DOME_RX * 1.5);
    face.setColorAt(0.0, color.lighter(145));
    face.setColorAt(0.55, color);
    face.setColorAt(1.0, color.darker(150));
    p.setBrush(face);
    p.drawEllipse(ellipseRect(top, DOME_RX, DOME_RY));

    // odsjaj
    p.setPen(Qt::NoPen);
    p.save();
    p.translate(top + QPointF(-30, -30));
    p.rotate(-18);                       // prati zakrivljenost ivice

    QLinearGradient shine(0, -18, 0, 18);
    shine.setColorAt(0.0, QColor(255, 255, 255, 170));
    shine.setColorAt(1.0, QColor(255, 255, 255, 0));   // bledi ka dole
    p.setBrush(shine);
    p.drawEllipse(ellipseRect(QPointF(0, 0), 42, 18));

    // mala ostra tacka svetla
    p.setBrush(QColor(255, 255, 255, 200));
    p.drawEllipse(ellipseRect(QPointF(-20, -5), 7, 4));
    p.restore();
}

void ColorButtonTaskWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    drawBackground(p);
    drawBase(p);
    drawDome(p);

    QFont f = font();
    f.setBold(true);
    f.setPointSize(17);
    p.setFont(f);
    p.setPen(Qt::white);
    p.drawText(QRect(24, 24, width() - 48, 68),
               Qt::AlignCenter | Qt::TextWordWrap,
               QStringLiteral("Pritisni dugme dok ne bude zeleno"));

    f.setPointSize(12);
    p.setFont(f);
    p.setPen(m_solved ? QColor(90, 240, 130) : QColor(190, 205, 230));
    p.drawText(QRect(0, height() - 40, width(), 26), Qt::AlignCenter,
               m_solved ? QStringLiteral("Gotovo!")
                        : QStringLiteral("Broj klikova: %1").arg(m_clicks));
}

void ColorButtonTaskWidget::mousePressEvent(QMouseEvent* event)
{
    if (m_solved || event->button() != Qt::LeftButton
        || !domePath(DOME_UP).contains(event->position())) {
        return;
    }

    m_pressed = true;
    m_anim.stop();
    m_anim.setDuration(70);
    m_anim.setKeyValues({{0.0, m_depth}, {1.0, 1.0}});
    m_anim.start();
}

void ColorButtonTaskWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (!m_pressed || event->button() != Qt::LeftButton) {
        return;
    }
    m_pressed = false;

    m_anim.stop();
    m_anim.setDuration(180);

    // Ako je mis otisao sa dugmeta, klik se ponistava.
    if (!domePath(DOME_UP).contains(event->position())) {
        m_anim.setKeyValues({{0.0, m_depth}, {1.0, 0.0}});
        m_anim.start();
        return;
    }

    // I kod veoma brzog klika dugme prvo utone do kraja, pa se vrati.
    m_anim.setKeyValues({{0.0, m_depth}, {0.35, 1.0}, {1.0, 0.0}});
    m_anim.start();
    nextColor();
}

void ColorButtonTaskWidget::nextColor()
{
    // Bira se jedna od 5 boja razlicitih od trenutne, da se svaki klik vidi.
    int next = QRandomGenerator::global()->bounded(static_cast<int>(COLORS.size()) - 1);
    if (next >= m_colorIndex) {
        ++next;
    }

    m_colorIndex = next;
    ++m_clicks;
    update();

    if (m_colorIndex == GREEN_INDEX) {
        m_solved = true;
        setCursor(Qt::ArrowCursor);
        emit solved();
    }
}