#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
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

signals:
        void connected();
        void disconnected();
        void messageReceived(const Message& msg);
        void errorOccurred(const QString& text);

private slots:
        void onTcpConnected();
        void onTcpDisconnected();
        void onReadyRead();
        void onSocketError();
private:
    void sendTcp(const Message& msg);
    void handleIncoming(const Message& msg);
    void resetSession();

    QTcpSocket m_socket;
    QByteArray m_buffer;

    int m_myId = -1;
};

#endif
