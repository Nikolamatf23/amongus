#include "ui/LobbyScreen.h"

LobbyScreen::LobbyScreen(QWidget* parent)
    : QWidget(parent)
{
}

void LobbyScreen::setHostMode(bool isHost)
{
    Q_UNUSED(isHost);
}

void LobbyScreen::updatePlayers(const QStringList& names)
{
    Q_UNUSED(names);
}
