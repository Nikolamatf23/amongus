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

void ClientController::chooseSkin(int skinId)
{
    sendMessage(MessageType::ChooseSkin, {{"skinId", skinId}});
}

void ClientController::requestKill()
{
    if (m_killTargetId < 0) {
        return;
    }
    sendMessage(MessageType::KillRequest, {{"targetId", m_killTargetId}});
    m_killTargetId = -1;   // sprecava dupli klik
}

bool ClientController::canKill() const {return m_killTargetId >= 0;}

bool ClientController::canReport() const {return m_nearBodyId >= 0;}

void ClientController::reportBody()
{
    if (m_nearBodyId < 0) {
        return;
    }
    sendMessage(MessageType::ReportBody, {{"bodyId", m_nearBodyId}});
    m_nearBodyId = -1;   // sprecava dupli klik
}

void ClientController::requestEmergency()
{
    sendMessage(MessageType::EmergencyMeeting);
}

void ClientController::completeTask(int taskId)
{
    sendMessage(MessageType::TaskCompleted, {{"taskId", taskId}});
}

void ClientController::castVote(int targetId)
{
    sendMessage(MessageType::Vote, {{"targetId", targetId}});
}

void ClientController::sendChat(const QString& text)
{
    const QString t = text.trimmed();
    if (t.isEmpty()) {
        return;
    }
    sendMessage(MessageType::ChatMessage, {{"text", t}});
}


void ClientController::requestVent(int roomIndex)
{
    if(!m_nearVent){
        return;
    }

    sendMessage(MessageType::Vent,{{"room",roomIndex}});
    m_nearVent=false;
}

bool ClientController::canVent() const
{
    return m_nearVent;
}

void ClientController::requestSabotage()
{
    if (!m_canSabotage) {
        return;
    }
    sendMessage(MessageType::Sabotage);
    m_canSabotage = false;   // sprecava dupli klik
}

bool ClientController::canSabotage()     const     {return m_canSabotage;}

void ClientController::sendMessage(MessageType type, const QJsonObject& content)
{
    m_client->send(Message(type, content));
}

// stanja

const GameState* ClientController::state() const    {return m_state;}
int  ClientController::myId() const                 {return m_myId;}
int ClientController::mySkinId() const
{
    const Player* me = m_state->player(m_myId);
    if (me == nullptr) {
        return 1;
    }
    return me->skinId();
}
bool ClientController::isConnected() const          {return m_client->isConnected();}
int  ClientController::phaseSeconds() const         {return m_phaseSeconds;}
int  ClientController::nearTaskId() const        {return m_nearTaskId;}
int  ClientController::killTargetId() const      {return m_killTargetId;}
bool ClientController::canCallEmergency() const  {return m_canEmergency;}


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
        case MessageType::StateSnapshot: {
            // Pozicije vodi udp pa zato applyPosition = false da ne bi i tcp updateovo poziciju igraca.
            m_state->fromJson(content, false);

            const Player* me = m_state->player(m_myId);
            if (me != nullptr && m_state->phase() == GamePhase::Playing) {
                emit roleReceived(me->role());
            }

            m_nearBodyId   = content.value("nearBodyId").toInt(-1);
            m_nearTaskId   = content.value("nearTaskId").toInt(-1);
            m_killTargetId = content.value("killTargetId").toInt(-1);
            m_canEmergency = content.value("canEmergency").toBool(false);
            m_nearVent = content.value("nearVent").toBool(false);
            m_canSabotage = content.value("canSabotage").toBool(false);
            emit stateChanged();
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

        case MessageType::ChatMessage:
            emit chatReceived(ChatMessage::fromJson(content));
            break;

        case MessageType::VoteResult:
            emit voteResult(content.value("ejectedId").toInt(-1),
                            content.value("wasImpostor").toBool(false));
            break;

        case MessageType::GameOver:
            // saljemo i rolove da bi se moglo prikazati na ekranu
            if (content.contains("players")) {
                m_state->fromJson(content);
            }
            emit gameOver(static_cast<Winner>(content.value("winner").toInt()));
            break;

    default:
        break;
    }
}
