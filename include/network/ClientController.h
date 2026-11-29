#ifndef CLIENTCONTROLLER_H
#define CLIENTCONTROLLER_H

#include <QObject>
#include <QPointF>
#include <QString>
#include <QJsonObject>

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

    // stanje za UI
    const GameState* state() const;
    int  myId() const;
    bool isConnected() const;
    int  phaseSeconds() const;

    signals:
        void lobbyChanged();
        void stateChanged();
        void phaseChanged(GamePhase ph);
        void connectionLost();
        void errorOccurred(const QString& text);   // za neuspelo povezivanje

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

    int  m_phaseSeconds = 0;
};

#endif
