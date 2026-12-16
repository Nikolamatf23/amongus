#include "ui/TaskProgressBar.h"

#include <QtMath>
#include <QPainter>
#include <QPainterPath>

TaskProgressBar::TaskProgressBar(QWidget* parent)
    : QProgressBar(parent)
{
    setupUi();
}

void TaskProgressBar::setupUi()
{
    // Opseg vrednosti progress bara
    setRange(0, 100);
    setValue(0);

    // Tekst progress bara
    setFormat(tr("Total tasks completed  %p%"));
    setTextVisible(true);

    // Dimenzije
    setFixedSize(300, 28);

    // Ne preuzima fokus tastature
    setFocusPolicy(Qt::NoFocus);

    // Klikovi prolaze kroz progress bar
    setAttribute(Qt::WA_TransparentForMouseEvents);

    // Providna pozadina
    setAutoFillBackground(false);
}

void TaskProgressBar::paintEvent(QPaintEvent*)
{
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing);

    // Pravougaonik progress bara
    const QRectF box = QRectF(rect()).adjusted(1, 1, -1, -1);

    // Zaobljene ivice
    QPainterPath shape;
    shape.addRoundedRect(box, 6, 6);

    // Cuvamo trenutno stanje painter-a
    p.save();

    // Ogranicavamo iscrtavanje na oblik progress bara
    p.setClipPath(shape);

    // Racunanje sirine popunjenog dela
    QRectF fill = box;

    fill.setWidth(box.width() * value() / 100.0);

    // Zelena boja popunjenog dela
    p.fillRect(fill, QColor("#23C863"));

    // Vracamo prethodno stanje painter-a
    p.restore();

    // Crni okvir progress bara
    p.setPen(QPen(QColor("#111827"), 2));
    p.drawPath(shape);

    // Podesavanje fonta
    QFont f = font();

    f.setBold(true);
    f.setPixelSize(14);

    // Kreiranje teksta
    QPainterPath label;

    label.addText(0, 0, f, text());

    // Centriranje teksta
    const QPointF offset =
        box.center() - label.boundingRect().center();

    label.translate(offset);

    // Crna kontura oko slova
    p.strokePath(
        label,
        QPen(Qt::black, 3, Qt::SolidLine,
             Qt::RoundCap, Qt::RoundJoin)
    );

    // Bela boja slova
    p.fillPath(label, Qt::white);
}

void TaskProgressBar::updateProgress(double progress)
{
    setValue(qRound(progress * 100));
}