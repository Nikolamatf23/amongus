#include "network/ClientController.h"
#include "network/Client.h"
#include "game/GameState.h"

#include <QJsonArray>

ClientController::ClientController(Client* client, GameState* gamestate, QObject* parent)
: QObject(parent), m_client(client), m_state(gamestate)
{
    connect(m_client, &Client::connected, this, &ClientController::onConnected);
    connect(m_client, &Client::disconnected, this, &ClientController::onDisconnected);
    connect(m_client, &Client::messageReceived, this, &ClientController::onMessage);
    connect(m_client, &Client::errorOccurred, this, &ClientController::onError);
}

// veza

void ClientController::connectToServer(const QString& host, quint16 tcpPort, const QString& name)
{
    m_playerName = name;
    m_client->connectToHost(host, tcpPort);
}

void ClientController::disconnectFromServer()
{
    m_client->disconnectFromHost();
}

void ClientController::onConnected()
{
    sendMessage(MessageType::Join, {{"name", m_playerName}});
}

void ClientController::onDisconnected()
{
    emit connectionLost();
}

void ClientController::onError(const QString& text)
{
    emit errorOccurred(text);
}

// akcije

void ClientController::requestStart()
{
    sendMessage(MessageType::StartGame);
}

void ClientController::sendMoveInput(const QPointF& dir)
{
    sendMessage(MessageType::MoveInput, {{"dx", dir.x()}, {"dy", dir.y()}});
}

void ClientController::sendMessage(MessageType type, const QJsonObject& content)
{
    m_client->send(Message(type, content));
}

// stanja

const GameState* ClientController::state() const    {return m_state;}
int  ClientController::myId() const                 {return m_myId;}
bool ClientController::isConnected() const          {return m_client->isConnected();}
int  ClientController::phaseSeconds() const         {return m_phaseSeconds;}

// obrada poruka

void ClientController::onMessage(const Message& msg)
{
    Message incoming = msg;
    const QJsonObject content = incoming.get_messageContent();

    switch (incoming.type()) {

    case MessageType::JoinAccepted:
        m_myId = m_client->myId();
        break;

    case MessageType::LobbyUpdate:
        m_state->fromJson(content); // zovemo fju iz GameStatea koja prepisuje serverov gamestate u moj lokalni
        emit lobbyChanged();
        break;

    case MessageType::StartGame:
        m_state->fromJson(content);
        emit stateChanged();
        emit phaseChanged(m_state->phase());
        break;

    case MessageType::PhaseChanged: {
        const auto ph = static_cast<GamePhase>(content.value("phase").toInt());
        m_state->setPhase(ph);
        m_phaseSeconds = content.value("seconds").toInt(0);   // npr. 45
        emit phaseChanged(ph);
        break;
    }

        case MessageType::PositionSnapshot:
            // UDP: menja samo pozicije
            for (const QJsonValue& v : content.value("players").toArray()) {
                const QJsonObject pj = v.toObject();
                if (Player* p = m_state->player(pj.value("id").toInt(-1))) {
                    p->setPos(QPointF(pj.value("x").toDouble(),pj.value("y").toDouble()));
                }
            }
            emit stateChanged();
            break;

    default:
        break;
    }
}
