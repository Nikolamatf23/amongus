#include "network/Server.h"
#include "network/ClientConnection.h"

#include <QHostAddress>
#include <QTcpSocket>
#include <stdexcept>

Server::Server(QObject* parent)
    : QObject(parent)
{
    connect(&m_tcp, &QTcpServer::newConnection,
            this, &Server::onNewConnection);
}

bool Server::startListening(quint16 tcpPort)
{
    return m_tcp.listen(QHostAddress::Any, tcpPort);
}

void Server::stop()
{
    m_tcp.close();

    for (const PlayerNetworkSession& session : m_players) {
        if (session.tcpConnection != nullptr) {
            session.tcpConnection->deleteLater();
        }
    }

    m_players.clear();
    m_hostId = -1;
}

bool Server::trySendWithTCP(const Message& msg, MessageType type,
                            const PlayerNetworkSession& session)
{
    if (type == MessageType::Invalid) {
        return false;
    }

    if (session.tcpConnection == nullptr) {
        throw std::runtime_error("TCP connection is not set");
    }

    if (type == MessageType::JoinAccepted) {
        Message outgoing = msg;
        outgoing.get_messageContent()["playerId"] = session.tcpConnection->playerId();
        session.tcpConnection->send(outgoing);
        return true;
    }

    session.tcpConnection->send(msg);
    return true;
}

void Server::broadcast(const Message& msg)
{
    if (msg.type() == MessageType::Invalid) {
        throw std::invalid_argument("Server::broadcast: neispravna poruka");
    }

    for (const PlayerNetworkSession& session : m_players) {
        trySendWithTCP(msg, msg.type(), session);
    }
}

void Server::sendTo(int playerId, const Message& msg)
{
    if (msg.type() == MessageType::Invalid) {
        throw std::invalid_argument("Server::sendTo: neispravna poruka");
    }

    auto it = m_players.constFind(playerId);
    if (it == m_players.cend()) {
        throw std::invalid_argument("Invalid ID of a player");
    }

    trySendWithTCP(msg, msg.type(), it.value());
}

void Server::kick(int playerId)
{
    auto it = m_players.find(playerId);

    if (it == m_players.end()) {
        return;
    }

    PlayerNetworkSession session = it.value();

    m_players.erase(it);

    if (session.tcpConnection != nullptr) {
        session.tcpConnection->deleteLater();
    }

    emit playerDisconnected(playerId);
}

void Server::onNewConnection()
{
    while (m_tcp.hasPendingConnections()) {
        QTcpSocket* playerSocket = m_tcp.nextPendingConnection();

        if (playerSocket == nullptr) {
            continue;
        }

        int playerId = m_nextPlayerId++;

        ClientConnection* connection = new ClientConnection(
            playerSocket,
            playerId,
            this
            );

        // ClientConnection postaje vlasnik TCP socket-a.
        // time dobijamo da kada izbrisemo connexction brise se i playerSocket
        playerSocket->setParent(connection);

        PlayerNetworkSession session{};
        session.tcpConnection = connection;

        m_players.insert(playerId, session);

        connect(
            connection,
            &ClientConnection::messageReceived,
            this,
            &Server::messageReceived
            );

        connect(
            connection,
            &ClientConnection::disconnected,
            this,
            &Server::onPlayerDisconnected
            );

        emit playerConnected(playerId);
    }
}

void Server::onPlayerDisconnected(int playerId)
{
    auto it = m_players.find(playerId);

    if (it == m_players.end()) {
        return;
    }

    PlayerNetworkSession session = it.value();

    m_players.erase(it);

    if (session.tcpConnection != nullptr) {
        session.tcpConnection->deleteLater();
    }

    emit playerDisconnected(playerId);
}

bool Server::setHostId(int playerId)
{
    // Host mora imati postojecu mrežnu sesiju.
    // Vec izabranog hosta ne prepisujemo.
    if (m_hostId != -1 || !m_players.contains(playerId)) {
        return false;
    }

    m_hostId = playerId;
    return true;
}

int Server::hostId() const
{
    return m_hostId;
}

bool Server::isHost(int playerId) const
{
    return m_hostId != -1 &&
           playerId == m_hostId &&
           m_players.contains(playerId);
}
