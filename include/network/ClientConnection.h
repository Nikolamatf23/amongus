#ifndef CLIENTCONNECTION_H
#define CLIENTCONNECTION_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>

#include "network/Message.h"

// Jedna TCP veza ka jednom igracu (prva verzija: samo slanje).
class ClientConnection : public QObject
{
    Q_OBJECT

public:
    // KONSTRUKTOR: prima vec povezani socket od Server klase
    // i ID igraca kome ta konekcija pripada.
    explicit ClientConnection(
        QTcpSocket* playerSocket,
        int playerId,
        QObject* parent = nullptr
        );

    // GETTER: vraca ID igraca ove konekcije.
    int playerId() const;

    // METODA: pretvara Message u bajtove i salje ih ovom igracu.
    void send(const Message& message);

    // GETTER: vraca IP adresu povezanog klijenta.
    QHostAddress get_adress() const;

private:
    // POLJE: socket za komunikaciju sa jednim klijentom.
    QTcpSocket* m_playerSocket;

    // POLJE: ID igraca koji je Server dodelio ovoj konekciji.
    int m_playerId;
};

#endif // CLIENTCONNECTION_H
