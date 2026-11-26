#include "game/GameState.h"
#include "game/GameMap.h"
#include "game/Task.h"
#include "game/tasks/WireTask.h"
#include "game/GameTypes.h"


#include <QJsonObject>
#include <QJsonArray>

namespace{

// Duhovi mogu da završe zadatke, pa u napredak ulaze i zadaci mrtvih članova posade.
void countTasks(const QMap<int, Player>& players, int& done, int& total)
{
    done = 0;
    total = 0;
    for (const Player& p : players) {
        if (p.isImpostor()) {
            continue;
        }
        total += p.tasks().size();
        done  += p.completedTasks();
    }
}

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
            bool isFree=true;
            for(const Player& other : m_players){
                if(other.pos()==spawn){
                    isFree=false;
                    break;
                }
            }

            if(isFree){
                copy.setPos(spawn);
                break;
            }
        }
    }

    m_players.insert(copy.id(),copy);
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

GameMap* GameState::getMap() const
{
    return m_map;
}

void GameState::respawnPlayers()
{
    if (m_map == nullptr) {
        return;
    }
    const QVector<QPointF> spawns = m_map->spawnPoints();
    if (spawns.isEmpty()) {
        return;
    }

    const qsizetype playerCount = m_players.size();
    qsizetype i = 0;
    for (Player& p : m_players) {
        // Deli krug na približno jednake razmake. Četiri igrača koriste tačke 1, 3, 6 i 8.
        const qsizetype spawnIndex = i * spawns.size() / playerCount;
        p.setPos(spawns[spawnIndex]);
        p.setInputDir(QPointF());
        ++i;
    }
}

void GameState::addBody(const DeadBody& b)
{
    for (const DeadBody& existing : m_bodies) {
        if (existing.victimId() == b.victimId()) {
            return; // ID žrtve jednoznačno određuje telo u ovoj partiji.
        }
    }
    m_bodies.append(b);
}

QVector<DeadBody> GameState::bodies() const
{
    return m_bodies;
}

void GameState::clearBodies()
{
    m_bodies.clear();
}

double GameState::taskProgress() const
{
    // Udeo se računa iz zadataka dostupnih u ovoj instanci stanja igre.
    countTasks(m_players, m_tasksDone, m_tasksTotal);
    if (m_tasksTotal == 0) {
        return 0.0;
    }
    return static_cast<double>(m_tasksDone) / m_tasksTotal;
}

GamePhase GameState::phase() const
{
    return m_phase;
}

void GameState::setPhase(GamePhase phase)
{
    m_phase = phase;
}


QJsonObject GameState::toJson() const
{
    countTasks(m_players, m_tasksDone, m_tasksTotal);

    QJsonObject obj;
    obj["phase"]      = static_cast<int>(m_phase);
    obj["tasksDone"]  = m_tasksDone;
    obj["tasksTotal"] = m_tasksTotal;

    QJsonArray players;
    for (const Player& p : m_players) {
        players.append(playerToJson(p));
    }
    obj["players"] = players;

    QJsonArray bodies;
    for (const DeadBody& b : m_bodies) {
        QJsonObject bj;
        bj["victimId"] = b.victimId();
        bj["x"] = b.pos().x();
        bj["y"] = b.pos().y();
        bodies.append(bj);
    }
    obj["bodies"] = bodies;
    return obj;
}

Winner GameState::checkWinCondition() const
{
    if (m_phase == GamePhase::Lobby) {
        return Winner::None;
    }

    int impostors = 0;
    int crew = 0;
    for (const Player& p : m_players) {
        if (!p.isAlive()) {
            continue;
        }
        if (p.isImpostor()) {
            ++impostors;
        } else {
            ++crew;
        }
    }

    // 1) Nema zivih impostora -> posada pobedjuje.
    if (impostors == 0) {
        return Winner::Crewmates;
    }
    // Broj živih igrača ima prednost nad proverom završenih zadataka.
    if (impostors >= crew) {
        return Winner::Impostors;
    }
    // 3) Posada je zavrsila sve taskove.
    countTasks(m_players, m_tasksDone, m_tasksTotal);
    if (m_tasksTotal > 0 && m_tasksDone >= m_tasksTotal) {
        return Winner::Crewmates;
    }
    return Winner::None;
}
