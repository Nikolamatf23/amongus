#include "game/GameState.h"
#include "game/GameMap.h"
#include "game/Task.h"
#include "game/tasks/WireTask.h"
#include "game/GameTypes.h"



GameState::GameState(GameMap* map)
    : m_map(map){

}

GameState::~GameState()
{
    for(const Player& p : m_players){
        qDeleteAll(p.tasks());
    }
}



void GameState::addPlayer(const Player& p)
{
    if(p.id()<0 || m_players.contains(p.id()) || m_players.size()>=MAX_PLAYERS)
        return;

    Player copy = p;
    if(m_map!=nullptr || !m_map->spawnPoints().isEmpty()){
        const QVector<QPointF> spawns=m_map->spawnPoints();

        for(const QPointF& spawn : spawns){
            bool isFree=false;
            for(const Player& other : m_players){
                if(other.pos()!=spawn){
                    isFree=true;
                    break;
                }
            }

            if(isFree){
                copy.setPos(spawn);
                return;
            }
        }
    }
}

void GameState::removePlayer(int id)
{
    auto it=m_players.find(id);
    if(it==m_players.end())
        return;

    for(Task* t : it->tasks()){
        if(t!=nullptr)
            t->deleteLater();
    }

    m_players.erase(it);
}



// gore metode za Playera, dole za task