#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QMap>

#include "network/Message.h"
#include "network/PlayerNetworkSession.h"

// Prva verzija: samo TCP, prihvatanje konekcija.
class Server : public QObject
{
    Q_OBJECT

public:
    explicit Server(QObject* parent = nullptr);

    bool startListening(quint16 tcpPort);

    signals:
        void playerConnected(int playerId);

private slots:
    void onNewConnection();

private:
    QTcpServer m_tcp;

    // Jedan zapis po igracu.
    QMap<int, PlayerNetworkSession> m_players;

    int m_nextPlayerId = 1;
};

#endif // SERVER_H
