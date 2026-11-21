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
    //znaci kada stigne poruke preko socket-a automatski se pali
    //readyRead koji ce automatski da opali onReadyRead
    // koji ce dalje da procita pristigle podatke doda ih u bafer
    // proveri da li je stigla cela poruka
    // uradi fromBytes
    //i emituje-aktivira signal na serveru
    connect(m_playerSocket,
            &QTcpSocket::readyRead,
            this,
            &ClientConnection::onReadyRead);

    //&QTcpSocket::disconnected
    //Signal koji pratimo. Qt ga emituje kada se socket prekine.
    connect(m_playerSocket,
            &QTcpSocket::disconnected,
            this,
            &ClientConnection::onDisconnected);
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
