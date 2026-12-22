#ifndef DATATASKWIDGET_H
#define DATATASKWIDGET_H

#include "ui/TaskWidget.h"

#include <QRectF>

class QPainter;
class QMouseEvent;
class QPaintEvent;

// Task sa podacima: tablet sa dva foldera i trakom napretka.
// Klik na "Download" pokrece preuzimanje, traka se puni zelenom bojom
// DOWNLOAD_DURATION ms, a kada se napuni do kraja task je resen.
class DataTaskWidget : public TaskWidget
{
    Q_OBJECT

public:
    explicit DataTaskWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;

private:
    // Koliko traje preuzimanje (ms)
    static constexpr int DOWNLOAD_DURATION = 4000;

    // Napredak preuzimanja, od 0.0 do 1.0
    double m_progress = 0.0;

    // Igrac je kliknuo Download
    bool m_started = false;

    bool m_completed = false;

    QRectF screenRect() const;

    QRectF progressRect() const;

    QRectF buttonRect() const;

    void drawFrame(QPainter& painter) const;

    void drawScreen(QPainter& painter) const;

    void drawFolder(QPainter& painter, const QRectF& area, bool open) const;

    void drawLabels(QPainter& painter) const;

    void drawProgress(QPainter& painter) const;

    void drawButton(QPainter& painter) const;

    void startDownload();

    void complete();
};

#endif // DATATASKWIDGET_H
