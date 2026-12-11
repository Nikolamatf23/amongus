#ifndef GAMEOVERSCREEN_H
#define GAMEOVERSCREEN_H

// ============================================================================
//  GameOverScreen
//  Pobednik i otkrivene uloge svih igraca.
//
//  Dijagram:
//    - m_winnerLabel: QLabel*
//    - m_roleList: QListWidget*
//    + showResult(w: Winner, players)
// ============================================================================

#include "game/GameTypes.h"
#include "game/Player.h"

#include <QList>
#include <QPixmap>
#include <QWidget>

class QLabel;
class QListWidget;
class QPushButton;

class GameOverScreen : public QWidget
{
    Q_OBJECT

public:
    explicit GameOverScreen(QWidget* parent = nullptr);

    void showResult(Winner w, const QList<Player>& players);

signals:
    void backToMenuClicked();

protected:
    // Crta pozadinsku sliku preko celog ekrana ("cover": bez razvlacenja, visak se odseca).
    void paintEvent(QPaintEvent* event) override;

private:
    QLabel*      m_winnerLabel;
    QListWidget* m_roleList;
    QPushButton* m_backBtn;

    QPixmap      m_background;   // original iz :/ui/gameOverScreenBackground.jpg
    QPixmap      m_scaled;       // kes skalirane slike...
    QSize        m_scaledFor;    // ...i velicina ekrana za koju je skalirana
};

#endif // GAMEOVERSCREEN_H
