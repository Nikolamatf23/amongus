#include "game/Task.h"
#include "game/tasks/WireTask.h"

Task::Task(int id,
           const QString& name,
           const QPointF& stationPos,
           QObject* parent)
    : QObject(parent)
    , m_id(id)
    , m_name(name)
    , m_stationPos(stationPos)
{
}

int Task::id() const
{
    return m_id;
}

QString Task::name() const
{
    return m_name;
}

QPointF Task::stationPos() const
{
    return m_stationPos;
}

bool Task::isCompleted() const
{
    return m_completed;
}

void Task::markCompleted()
{
    if (m_completed) {
        return;               // signal samo jednom
    }
    m_completed = true;
    emit completed(m_id);
}



Task* Task::create(TaskType type,
                   int id,
                   const QString& name,
                   const QPointF& stationPos,
                   QObject* parent)
{

    switch(type){
    case TaskType::WireTask:
        return new WireTask(id,name,stationPos);
        break;
    }

    return nullptr;
}



































