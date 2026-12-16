#ifndef TASKSTATION_H
#define TASKSTATION_H

#include "game/Task.h"   // zbog TaskType

#include <QPointF>
#include <QString>

struct TaskStation
{
    QString  name;
    TaskType type;
    QPointF  pos;
};

#endif // TASKSTATION_H