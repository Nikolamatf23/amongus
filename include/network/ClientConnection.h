#ifndef CLIENTCONNECTION_H
#define CLIENTCONNECTION_H

#include <QObject>
#include <QTcpSocket>
#include <QByteArray>
#include <QHostAddress>

#include "network/Message.h"

class ClientConnection : public QObject
{
    // Omogucava Qt signale i slotove.
    Q_OBJECT

public:
    // KONSTRUKTOR: prima vec povezani socket od Server klase
    // i ID igraca kome ta konekcija pripada.
    explicit ClientConnection(
        QTcpSocket* playerSocket,
        int playerId,
        QObject* parent = nullptr
        );

    // getter vraca ID igraca ove konekcije.
    int playerId() const;

    // pretvara Message u bajtove i salje ih ovom igracu.
    void send(const Message& message);

    // getter vraca IP adresu povezanog klijenta.
    QHostAddress get_adress() const;

    signals:
        // signla obavestava Server da je stigla kompletna poruka.
        // ID se uzima iz ove konekcije.
        void messageReceived(int playerId, const Message& message);

    //signal obavestav Server da je ovaj igrac prekinuo vezu.
    void disconnected(int playerId);

private slots:
    // slot cita pristigle bajtove, dopunjuje buffer
    // i izdvaja sve kompletne poruke.
    void onReadyRead();

    // slot se aktivira kada se socket diskonektuje.
    // Prosledjuje Server-u ID igraca koji je prekinuo vezu.
    void onDisconnected();

private:
    // socket za komunikaciju sa jednim klijentom.
    QTcpSocket* m_playerSocket;

    //cuva bajtove dok ne stigne kompletna poruka.
    QByteArray m_buffer;

    //id igraca koji je Server dodelio ovoj konekciji.
    int m_playerId;
};

#endif // CLIENTCONNECTION_H