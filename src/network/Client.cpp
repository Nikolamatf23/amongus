#include "network/Client.h"
#include <QtEndian>

namespace {
    constexpr qint64 MAX_MESSAGE_SIZE = 4 * 1024 * 1024;
}

Client::Client(QObject* parent)
    : QObject(parent)
{
    connect(&m_socket, &QTcpSocket::connected,this, &Client::onTcpConnected);
    connect(&m_socket, &QTcpSocket::disconnected,this, &Client::onTcpDisconnected);
    connect(&m_socket, &QTcpSocket::readyRead,this, &Client::onReadyRead);
    connect(&m_socket, &QAbstractSocket::errorOccurred,this, &Client::onSocketError);
}

int Client::myId() const {   // tip mora tačno da odgovara deklaraciji u Client.h
    return m_myId;
}

void Client::connectToHost(const QString& host, quint16 tcpPort)
{
    resetSession();
    m_socket.connectToHost(host, tcpPort);
}

void Client::disconnectFromHost()
{
    m_socket.disconnectFromHost();
}

bool Client::isConnected() const
{
    if (m_socket.state() == QAbstractSocket::ConnectedState)
        return true;
    return false;
}

void Client::resetSession()
{
    m_buffer.clear();
}

//slanje

void Client::send(const Message& msg)
{
    sendTcp(msg);
}

void Client::sendTcp(const Message& msg)
{
    if (!isConnected()) {
        return;
    }

    const QByteArray body = msg.toBytes();

    QByteArray header(4, 0);
    qToBigEndian<quint32>(static_cast<quint32>(body.size()),header.data());

    m_socket.write(header + body);
}

//TCP

void Client::onTcpConnected()
{
    emit connected();
}

void Client::onTcpDisconnected()
{
    emit disconnected();
}

void Client::onSocketError()
{
    emit errorOccurred(m_socket.errorString());
}

void Client::onReadyRead()
{
    m_buffer.append(m_socket.readAll());

    while (true) {
        if (m_buffer.size() < 4) {
            return;
        }

        const quint32 messageSize = qFromBigEndian<quint32>(m_buffer.constData());

        if (messageSize > MAX_MESSAGE_SIZE) {
            emit errorOccurred("Server je poslao neispravnu poruku.");
            m_buffer.clear();
            m_socket.abort();
            return;
        }

        if (m_buffer.size() < 4 + static_cast<qint64>(messageSize)) {
            return;   // nije stigla cela poruka
        }

        const QByteArray messageBytes = m_buffer.mid(4, messageSize);
        m_buffer.remove(0, 4 + messageSize); // skidamo sa bafera procitanu poruku

        Message message = Message::fromBytes(messageBytes);
        if (message.type() == MessageType::Invalid) {
            continue;
        }

        handleIncoming(message);
    }
}

void Client::handleIncoming(const Message& msg)
{
    Message incoming = msg;
    const QJsonObject content = incoming.get_messageContent();

    switch (msg.type()) {
        case MessageType::JoinAccepted:
            m_myId = content.value("playerId").toInt(-1);
            break;

        default:
            break;
    }

    emit messageReceived(msg);
}
