#include "game/tasks/ColorButtonTask.h"

ColorButtonTask::ColorButtonTask(int id,
                                 const QString& name,
                                 const QPointF& stationPos,
                                 QObject* parent)
    : Task(id, name, stationPos, parent)
{
}

TaskType ColorButtonTask::type() const
{
    return TaskType::ColorButtonTask;
}