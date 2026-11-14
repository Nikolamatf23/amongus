#include "ui/GameOverScreen.h"

GameOverScreen::GameOverScreen(QWidget* parent)
    : QWidget(parent)
{
}

void GameOverScreen::showResult(Winner w, const QList<Player>& players)
{
    Q_UNUSED(w);
    Q_UNUSED(players);
}
