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

#include "game/Player.h"

#include <QList>
#include <QPixmap>
#include <QTimer>
#include <QWidget>

class ChatWidget;
class QLabel;
class QListWidget;
class QPushButton;

class VotingScreen : public QWidget
{
    Q_OBJECT

public:
    explicit VotingScreen(QWidget* parent = nullptr);

    // Puni listu igraca i pokrece odbrojavanje od 'seconds' sekundi.
    // Mrtvi igraci su sivi i ne mogu se izabrati; mrtav igrac ne glasa.
    void setup(const QList<Player>& players, int myId, int seconds);

    void setVotingEnabled(bool enabled);
    void showResult(int ejectedId, bool wasImpostor);
    // Ispisuje zasto je sastanak sazvan. bodyId je id ubijenog igraca
    // (DeadBody::victimId), -1 = hitni sastanak (Emergency dugme).
    // Zvati posle setup(), jer se ime trazi u listi igraca.
    void setReason(int bodyId);

    ChatWidget* chat() const;

signals:
    void voteCast(int targetId);   // -1 = Skip

protected:
    // Crta pozadinsku sliku preko celog ekrana ("cover": bez razvlacenja, visak se odseca).
    void paintEvent(QPaintEvent* event) override;

private slots:
    void onTick();

private:
    void castVote(int targetId);
    void updateTimerLabel();

    QListWidget* m_playerList;
    QPushButton* m_voteBtn;
    QPushButton* m_skipBtn;
    QLabel*      m_timerLabel;
    QLabel*      m_resultLabel;
    QLabel*      m_reasonLabel;
    ChatWidget*  m_chat;
    QTimer       m_countdown;

    QList<Player> m_players;
    int  m_secondsLeft = 0;
    bool m_iAmAlive = true;
    bool m_hasVoted = false;

    QPixmap m_background;   // original iz :/ui/votingScreenBackground.png
    QPixmap m_scaled;       // kes skalirane slike...
    QSize   m_scaledFor;    // ...i velicina ekrana za koju je skalirana
};

#endif // VOTINGSCREEN_H
