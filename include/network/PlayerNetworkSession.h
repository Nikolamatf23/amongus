#ifndef PLAYERNETWORKSESSION_H
#define PLAYERNETWORKSESSION_H

class ClientConnection;

// Jedan zapis po igracu u Server.m_players.
// Prva verzija: samo TCP veza. UDP polja se dodaju u nedelji 4.
struct PlayerNetworkSession
{
    ClientConnection* tcpConnection = nullptr;
};

#endif // PLAYERNETWORKSESSION_H
