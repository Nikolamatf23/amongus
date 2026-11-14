#include "ui/VotingScreen.h"

VotingScreen::VotingScreen(QWidget* parent)
    : QWidget(parent)
{
}

void VotingScreen::setup(const QList<Player>& players)
{
    Q_UNUSED(players);
}

void VotingScreen::setVotingEnabled(bool enabled)
{
    Q_UNUSED(enabled);
}

void VotingScreen::showResult(int ejectedId, bool wasImpostor)
{
    Q_UNUSED(ejectedId);
    Q_UNUSED(wasImpostor);
}

void VotingScreen::setReason(int bodyId)
{
    Q_UNUSED(bodyId);
}
