#ifndef VOTINGSCREEN_H
#define VOTINGSCREEN_H

// ============================================================================
//  VotingScreen
//  Sastanak: lista igraca za glasanje, Skip, odbrojavanje i chat.
//
//  Dijagram:
//    - m_playerList: QListWidget*    - m_skipBtn: QPushButton*
//    - m_timerLabel: QLabel*         - m_chat: ChatWidget*
//    - m_countdown: QTimer
//    + setup(players)
//    + setVotingEnabled(bool)
//    + showResult(ejectedId, wasImpostor)
//    + setReason(bodyId)   // -1: hitni sastanak
// ============================================================================

#include <QList>
#include <QTimer>
#include <QWidget>

class ChatWidget;
class QLabel;
class QListWidget;
class QPushButton;

// TODO: zameniti sa #include "game/Player.h" kad model bude popunjen.
class Player;

class VotingScreen : public QWidget
{
    Q_OBJECT

public:
    explicit VotingScreen(QWidget* parent = nullptr);

    void setup(const QList<Player>& players);
    void setVotingEnabled(bool enabled);
    void showResult(int ejectedId, bool wasImpostor);
    void setReason(int bodyId);   // -1 = hitni sastanak (Emergency dugme)

private:
    QListWidget* m_playerList = nullptr;
    QPushButton* m_skipBtn    = nullptr;
    QLabel*      m_timerLabel = nullptr;
    ChatWidget*  m_chat       = nullptr;
    QTimer       m_countdown;
};

#endif // VOTINGSCREEN_H
