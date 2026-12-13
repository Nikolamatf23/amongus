#include "game/tasks/ConnectDotsTask.h"

ConnectDotsTask::ConnectDotsTask(int id,
                                 const QString& name,
                                 const QPointF& stationPos,
                                 QObject* parent)
    : Task(id, name, stationPos, parent)
{
}

TaskType ConnectDotsTask::type() const
{
    return TaskType::ConnectDotsTask;
}