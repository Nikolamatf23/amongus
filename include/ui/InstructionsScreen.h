#ifndef INSTRUCTIONSSCREEN_H
#define INSTRUCTIONSSCREEN_H

#include <QPixmap>
#include <QWidget>

class QString;

class InstructionsScreen : public QWidget
{
    // Q_OBJECT;

public:
    explicit InstructionsScreen(QWidget* parent=nullptr);

// signals:
//     void backClicked();

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    QWidget* makeSection(const QString& title, const QString& accent, const QString& html);

    QPixmap m_background;
    QPixmap m_scaled;
    QSize m_scaledFor;
};

#endif // INSTRUCTIONSSCREEN_H
