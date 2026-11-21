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
    QTcpSocket m_socket;
    QByteArray m_buffer;
};

#endif
