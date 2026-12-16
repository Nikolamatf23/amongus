#ifndef GAME_STATE_H
#define GAME_STATE_H


#include "game/DeadBody.h"
#include "game/GameTypes.h"
#include "game/Player.h"

#include<QMap>
#include<QJsonObject>

class GameMap;

class GameState
{
public:
    explicit GameState(GameMap* map=nullptr);
    ~GameState();

    GameState(const GameState& other)=delete;
    GameState& operator=(const GameState& other)=delete;

    void addPlayer(const Player& p);
    void removePlayer(int id);

    Player* player(int id);
    const Player* player(int id)const;

    QList<Player> players() const;
    QList<Player> alivePlayers() const;

    GameMap* getMap() const;
    void respawnPlayers();

    void addBody(const DeadBody& b);
    QVector<DeadBody> bodies() const;
    void clearBodies();

    double taskProgress() const;
    double globalTaskProgress() const;

    Winner checkWinCondition() const;



    GamePhase phase()const;
    void setPhase(GamePhase phase);

    QJsonObject toJson()const;
    void fromJson(const QJsonObject& obj,bool applyPosition=true);

private:
    QMap<int,Player> m_players;
    QVector<DeadBody> m_bodies;
    GamePhase m_phase=GamePhase::Lobby;
    GameMap* m_map=nullptr;

    mutable int m_tasksDone=0;
    mutable int m_tasksTotal=0;
    // Globalni napredak taskova dobijen od servera
    double m_globalTaskProgress = 0.0;
};

#endif