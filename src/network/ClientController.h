#ifndef CLIENTCONTROLLER_H
#define CLIENTCONTROLLER_H

#include <QObject>
#include <QPointF>
#include <QString>
#include <QJsonObject>

#include "game/ChatMessage.h"
#include "game/GameTypes.h"
#include "network/Message.h"

class Client;
class GameState;

// UI akcije pretvara u Message i salje preko Clienta serveru
// Poruke sa servera upisuje u lokalnu kopiju GameState-a i javlja UI preko signala
class ClientController : public QObject
{
    Q_OBJECT

public:
    ClientController(Client* client, GameState* state, QObject* parent = nullptr);

    void connectToServer(const QString& host, quint16 tcpPort, const QString& name);
    void disconnectFromServer();

    // akcije igraca
    void requestStart();
    void sendMoveInput(const QPointF& dir);
    void requestKill();
    void reportBody();
    void chooseSkin(int skinId);
    bool canReport() const;
    bool canKill() const;
    void requestEmergency();
    void completeTask(int taskId);
    void castVote(int targetId);
    void sendChat(const QString& text);

    // stanje za UI
    const GameState* state() const;
    int  myId() const;
    int mySkinId() const;
    bool isConnected() const;

    // Server racuna, klijent samo prikazuje (stize u StateSnapshot-u).
    int  nearTaskId() const;
    int  killTargetId() const;
    bool canCallEmergency() const;
    int  phaseSeconds() const;

    void requestVent(int roomIndex);
    bool canVent() const;
    void requestSabotage();
    bool canSabotage() const;

signals:
    void lobbyChanged();
    void stateChanged();
    void roleReceived(Role role);
    void phaseChanged(GamePhase ph);
    void chatReceived(const ChatMessage& msg);
    void voteResult(int ejectedId, bool wasImpostor);
    void gameOver(Winner w);
    void connectionLost();
    void errorOccurred(const QString& text);

private slots:
    void onConnected();
    void onDisconnected();
    void onMessage(const Message& msg);
    void onError(const QString& text);

private:
    void sendMessage(MessageType type, const QJsonObject& content = QJsonObject());

    Client*    m_client;
    GameState* m_state;
    int        m_myId = -1;
    QString    m_playerName;

    int  m_nearTaskId = -1;
    int  m_nearBodyId = -1;
    int  m_killTargetId = -1;
    bool m_canEmergency = false;
    bool m_nearVent = false;
    int  m_phaseSeconds = 0;
    bool m_canSabotage = false;
};

#endif
