#include "game/GameState.h"
#include "game/GameMap.h"
#include "game/Task.h"
#include "game/tasks/WireTask.h"
#include "game/GameTypes.h"


#include <QJsonObject>
#include <QJsonArray>

namespace{

QJsonObject taskToJson(const Task* t){
    QJsonObject obj;

    obj["id"]=t->id();
    obj["name"]=t->name();
    obj["type"]=QString::fromLatin1(t->metaObject()->className());
    obj["x"]=t->stationPos().x();
    obj["y"]=t->stationPos().y();
    obj["completed"]=t->isCompleted();

    return obj;
}

QJsonObject playerToJson(const Player& p)
{
    QJsonObject obj;
    obj["id"]           = p.id();
    obj["name"]         = p.name();
    obj["skinId"]        = p.skinId();
    obj["x"]            = p.pos().x();
    obj["y"]            = p.pos().y();
    obj["role"]         = static_cast<int>(p.role());
    obj["alive"]        = p.isAlive();
    obj["killCooldown"] = p.killCooldown();

    QJsonArray tasks;
    for (const Task* t : p.tasks()) {
        if (t != nullptr) {
            tasks.append(taskToJson(t));
        }
    }
    obj["tasks"] = tasks;
    return obj;
}

}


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
    if(m_map!=nullptr && !m_map->spawnPoints().isEmpty()){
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

Player* GameState::player(int id)
{
    auto it=m_players.find(id);
    return it!=m_players.end()? &it.value() : nullptr;
}

const Player* GameState::player(int id)const
{
    auto it=m_players.find(id);
    return it!=m_players.end()? &it.value() : nullptr;
}


QList<Player> GameState::players() const
{
    return m_players.values();
}


QList<Player> GameState::alivePlayers() const
{
    QList<Player> result;

    for(const Player& p : m_players.values()){
        if(p.isAlive())
            result.append(p);
    }

    return result;
}



// gore metode za Playera, dole za task