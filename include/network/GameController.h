#ifndef GameController_H
#define GameController_H

#include <QObject>
#include <QTimer>

#include "network/Message.h"

#include "Server.h"
#include "game/VotingSession.h"
#include "game/GameState.h"

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>


class GameController : public QObject
{
private:
    Server* m_server;
    GameState* m_state;

    QTimer m_tickTimer;
    QTimer m_snapshotTimer; // PositionSnapshot: 50 ms
    QTimer m_meetingTimer;
    VotingSession* m_voting = nullptr;
    QTimer m_stateSnapshotTimer;


    //uvodim i m_tickClock, meri proteklo vreme za računanje dt
    //- vreme koje je prošlo od
    //prethodnog poziva tick(), izraženo u sekundama.
    QElapsedTimer m_tickClock;
    quint32 m_positionSnapshotTick = 0;

    double m_emergencyCooldown;

    //constexpr znači da vrednost mora biti poznata kada se program bude kompajlirao
    static constexpr double TASK_RANGE         = 70.0;  // px
    static constexpr double KILL_RANGE         = 65.0;  // px
    static constexpr double KILL_COOLDOWN      = 25.0;  // sekundi
    static constexpr double REPORT_RANGE = 70.0;  // px


    static constexpr double MOVE_SPEED         = 180.0; // px/s
    static constexpr double DISCUSSION_TIME    = 30.0;  // sekundi
    static constexpr double VOTING_TIME        = 45.0;  // sekundi

    static constexpr double EMERGENCY_RANGE    = 70.0;  // px
    static constexpr double EMERGENCY_COOLDOWN = 30.0;  // sekundi

    static constexpr int    SKIN_COUNT         = 16;

    void handleChooseSkin(int playerId, const Message& msg);
    void handleJoin(int playerId, const Message& msg);
    void handleMove(int playerId, const Message& msg);
    void handleKill(int playerId, const Message& msg);
    void handleReport(int playerId, const Message& msg);
    void handleTaskCompleted(int playerId, const Message& msg);
    void handleVote(int playerId, const Message& msg);
    void handleChat(int playerId, const Message& msg);
    void handleEmergency(int playerId, const Message& msg);
    bool canCallEmergency(int playerId);
    void handleStartGame(int playerId, const Message& msg);

    void assignRoles();
    void assignTasks();

    void startMeeting(int callerId, int bodyId);
    void checkWin();

    void sendLobbyUpdate();
    void sendSnapshot();
    void sendPhaseChanged();


private slots:

    void onMessage(int playerId, const Message& msg);
    void onPlayerLeft(int playerId);
    void tick();
    void sendPositions();
    void endMeeting();
    void onMeetingTimeout();

    public:
       explicit GameController(
        Server* server,
        GameState* state,
        QObject* parent = nullptr
        );


        ~GameController() override;

        void startGame();
};








#endif
