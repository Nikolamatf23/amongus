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
    // Crta tamnu pozadinu sa zvezdama (bez slike).
    void paintEvent(QPaintEvent* event) override;

private slots:
    void onTick();

private:
    void castVote(int targetId);
    void updateTimerLabel();
    // Ukljucuje/iskljucuje listu i dugmad i osvezava tekst iznad tajmera
    // i ispod naslova "Igraci" (sta igrac trenutno moze da uradi).
    void updateControls();

    QListWidget* m_playerList;
    QPushButton* m_voteBtn;
    QPushButton* m_skipBtn;
    QLabel*      m_timerCaption;
    QLabel*      m_timerLabel;
    QLabel*      m_resultLabel;
    QLabel*      m_reasonLabel;
    QLabel*      m_hintLabel;
    ChatWidget*  m_chat;
    QTimer       m_countdown;

    QList<Player> m_players;
    int  m_secondsLeft = 0;
    bool m_iAmAlive = true;
    bool m_hasVoted = false;
    // Faza Voting (glasanje otvoreno); u fazi Discussion je false.
    bool m_votingOpen = false;
    // Stigao je rezultat glasanja (showResult).
    bool m_finished = false;
};

#endif // VOTINGSCREEN_H
