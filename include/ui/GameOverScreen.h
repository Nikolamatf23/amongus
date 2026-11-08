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

#include <QList>
#include <QWidget>

class QLabel;
class QListWidget;

// TODO: zameniti sa #include "game/GameTypes.h" i "game/Player.h"
//       kad model bude popunjen.
enum class Winner;
class Player;

class GameOverScreen : public QWidget
{
    Q_OBJECT

public:
    explicit GameOverScreen(QWidget* parent = nullptr);

    void showResult(Winner w, const QList<Player>& players);

private:
    QLabel*      m_winnerLabel = nullptr;
    QListWidget* m_roleList    = nullptr;
};

#endif // GAMEOVERSCREEN_H
