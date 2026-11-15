#include "network/ClientConnection.h"

#include <QDataStream>
#include <QIODevice>

ClientConnection::ClientConnection(
    QTcpSocket* playerSocket,
    int playerId,
    QObject* parent
    )
    : QObject(parent),
    m_playerSocket(playerSocket),
    m_playerId(playerId)
{
}

int ClientConnection::playerId() const
{
    return m_playerId;
}

QHostAddress ClientConnection::get_adress() const
{
    return m_playerSocket->peerAddress();
}

void ClientConnection::send(const Message& message)
{
    QByteArray messageBytes = message.toBytes();

    // Zaglavlje cuva velicinu JSON poruke.
    QByteArray header;

    QDataStream stream(
        &header,
        QIODevice::WriteOnly
        );

    stream.setByteOrder(
        QDataStream::BigEndian
        );

    stream << quint32(messageBytes.size());

    // Paket: [velicina poruke][JSON bajtovi]
    QByteArray packet = header + messageBytes;

    m_playerSocket->write(packet);
}
