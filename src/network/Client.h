#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QHostAddress>
#include <QByteArray>
#include <QString>
#include <QTimer>

#include "network/Message.h"

class Client : public QObject
{
    Q_OBJECT

public:
    explicit Client(QObject* parent = nullptr);

    void connectToHost(const QString& host, quint16 tcpPort);
    void disconnectFromHost();

    void send(const Message& msg);

    bool isConnected() const;
    int myId() const;
    bool isUdpReady() const;

signals:
        void connected();
        void disconnected();
        void messageReceived(const Message& msg);
        void errorOccurred(const QString& text);

private slots:
        void onTcpConnected();
        void onTcpDisconnected();
        void onReadyRead();
        void onUdpReadyRead();
        void registerUdp();
        void onSocketError();
private:
    void sendTcp(const Message& msg);
    void sendUdp(const Message& msg);
    void handleIncoming(const Message& msg);
    void resetSession();

    QTcpSocket m_socket;
    QByteArray m_buffer;

    QUdpSocket m_udp;
    QHostAddress m_serverAddress;
    quint16 m_serverUdpPort = 0;

    QString m_udpToken;
    bool m_udpReady = false;

    quint32 m_moveTick = 0;
    quint32 m_lastPositionTick = 0;
    quint32 m_phaseId = 0;

    QTimer m_udpRegisterTimer;
    int m_registerAttempts = 0;

    int m_myId = -1;
};

#endif
