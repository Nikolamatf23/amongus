#include "network/Server.h"
#include "network/ClientConnection.h"

#include <QTcpSocket>

Server::Server(QObject* parent)
    : QObject(parent)
{
    connect(&m_tcp,
            &QTcpServer::newConnection,
            this,
            &Server::onNewConnection
            );
}

// MainWindow poziva ovo kada host pokrene server.
bool Server::startListening(quint16 tcpPort)
{
    return m_tcp.listen(QHostAddress::Any, tcpPort);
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
        // time dobijamo da kada izbrisemo connection brise se i playerSocket
        playerSocket->setParent(connection);

        PlayerNetworkSession session;
        session.tcpConnection = connection;

        m_players.insert(playerId, session);

        emit playerConnected(playerId);
    }
}
