#include "game/tasks/PotentiometerTask.h"

PotentiometerTask::PotentiometerTask(
    int id,
    const QString& name,
    const QPointF& stationPos,
    QObject* parent
)
    : Task(id, name, stationPos, parent)
{
}

TaskType PotentiometerTask::type() const
{
    return TaskType::PotentiometerTask;
}