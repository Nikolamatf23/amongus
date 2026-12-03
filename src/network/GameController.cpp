#include "network/GameController.h"

#include "game/GameState.h"
#include "game/Player.h"
#include "network/Server.h"

#include <QJsonArray>
#include <QJsonObject>

#include "game/VotingSession.h"

#include <QRandomGenerator>
#include <QSet>

#include "game/GameMap.h"
#include "game/Task.h"
#include "game/tasks/WireTask.h"


#include<iostream>

GameController::GameController(Server* server,
                               GameState* state,
                               QObject* parent)
: QObject(parent),
m_server(server),
m_state(state),
m_voting(nullptr)
{
    m_emergencyCooldown = 0.0;             // Bez početnog čekanja za hitni sastanak
    m_tickTimer.setInterval(20);           // Ažuriranje igre na 20 ms
    m_snapshotTimer.setInterval(50);       // Slanje pozicija na 50 ms
    m_meetingTimer.setSingleShot(true);    // Ističe jednom po pokretanju

    connect(
    m_server,
    &Server::messageReceived, this,
    &GameController::onMessage
    );
    connect(
    m_server,
    &Server::playerDisconnected, this,
    &GameController::onPlayerLeft
    );

    // na otkuzaj tajmera m_tuckTimer cemo aktivirati funkciju tick koja ce azurirati igru
    connect(
        &m_tickTimer, &QTimer::timeout,
        this, &GameController::tick
    );

    // na otkuzaj tamera m_snapshotTimer saljemo pozivije igraca
    connect(
        &m_snapshotTimer, &QTimer::timeout,
        this, &GameController::sendPositions
    );


    // kada tajmer m_meetingTimer zavrsava se meeting
    connect(
        &m_meetingTimer, &QTimer::timeout,
        this, &GameController::endMeeting
    );
}


GameController::~GameController()
{
    delete m_voting;
}

void GameController::startGame()
{
    if (m_state->players().size() < 4 ||
        m_state->phase() != GamePhase::Lobby) {
        return;
        }

    assignRoles();
    assignTasks();


    const auto players = m_state->players();

    for (const auto& copy : players) {
        Player* player = m_state->player(copy.id());

        player->setInputDir(QPointF(0, 0));
        player->setAlive(true);
        player->setKillCooldown(
            player->isImpostor() ? KILL_COOLDOWN : 0.0
        );
    }
    m_state->setPhase(GamePhase::Playing);
    m_emergencyCooldown = EMERGENCY_COOLDOWN;

    QJsonObject publicState = m_state->toJson();
    QJsonArray publicPlayers = publicState["players"].toArray();

    for (int i = 0; i < publicPlayers.size(); ++i)
    {
        QJsonObject player = publicPlayers[i].toObject();

        player.remove("role");
        player.remove("tasks");
        player.remove("killCooldown");

        publicPlayers[i] = player;
    }

    publicState["players"] = publicPlayers;

    m_server->broadcast(
        Message(MessageType::StartGame, publicState));

    sendSnapshot();

    m_tickTimer.start();
    m_snapshotTimer.start();

};

void GameController::assignRoles()
{
    const auto players = m_state->players();
    const int playerCount = static_cast<int>(players.size());

    if (playerCount < 4) {
        return;
    }
    // u zavisnosti od broja igraca biramo koliko impostora imamo
    const int impostorCount =
        playerCount >= 10 ? 3 :
        playerCount >= 7  ? 2 : 1;

    QSet<int> impostorIndices;

    while (impostorIndices.size() < impostorCount) {
        const int index =
            QRandomGenerator::global()->bounded(playerCount);

        impostorIndices.insert(index);
    }

    for (int i = 0; i < playerCount; ++i) {
        Player* player = m_state->player(players[i].id());

        player->setRole(
            impostorIndices.contains(i)
                ? Role::Impostor
                : Role::Crewmate
        );
    }
}
void GameController::handleStartGame( int playerId, const Message& msg)
{
    if (!m_server->isHost(playerId) ||
        m_state->player(playerId) == nullptr) {
        return;
        }

    startGame();
}

// onMessage ce na osnovu tipa poruke da pozove odgovarajuci handler za nju
void GameController::onMessage(int playerId, const Message& msg)
{
    switch (msg.type())
    {
    case MessageType::Join:
        handleJoin(playerId, msg);
        break;
    case MessageType::MoveInput:
        handleMove(playerId, msg);
        break;
    case MessageType::KillRequest:
        handleKill(playerId, msg);
        break;
    case MessageType::ReportBody:
        handleReport(playerId, msg);
        break;
    case MessageType::TaskCompleted:
        handleTaskCompleted(playerId, msg);
        break;
    case MessageType::Vote:
        handleVote(playerId, msg);
        break;
    case MessageType::ChatMessage:
        handleChat(playerId, msg);
        break;
        case MessageType::StartGame:
        handleStartGame(playerId, msg);
        break;
    case MessageType::EmergencyMeeting:
        //on ce prvo pozvati canCallEmergency
        handleEmergency(playerId, msg);
        break;
        case MessageType::ChooseSkin:
            handleChooseSkin(playerId, msg);
            break;
    default:
        break;

    }
}
void GameController::handleJoin(int playerId, const Message& msg)
{
    bool conditions = m_state->phase() == GamePhase::Lobby &&
        m_state->players().size() <= 16 &&
        m_state->player(playerId) == nullptr;

    Message incoming = msg;
    QJsonObject playerJson = incoming.get_messageContent();
    QString name = playerJson.value("name").toString().trimmed();

    for (const auto& copy : m_state->players())
    {
        if (copy.name() == name)
            conditions = false;
    }
    //proverimo jos da li je ime prazno i da li je dozvoljene duzine
    conditions = conditions && !name.isEmpty() && name.size() <= 20;

    if (!conditions)
    {
        return;
    }

    Player player(playerId, name);

    m_state->addPlayer(player);

    if (m_server->hostId() == -1) {
        m_server->setHostId(playerId);
    }

    m_server->sendTo(playerId, Message(MessageType::JoinAccepted, QJsonObject{}));

    sendLobbyUpdate();
}

void GameController::sendLobbyUpdate()
{
    if (m_state->phase() != GamePhase::Lobby) {
        return;
    }

    const QJsonObject content = m_state->toJson();

    m_server->broadcast(
        Message(MessageType::LobbyUpdate, content)
    );
}