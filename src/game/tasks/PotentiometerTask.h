#ifndef POTENTIOMETERTASK_H
#define POTENTIOMETERTASK_H

#include "game/Task.h"

class PotentiometerTask : public Task
{
    Q_OBJECT

public:
    static constexpr int DIAL_COUNT = 5;

    PotentiometerTask(
        int id,
        const QString& name,
        const QPointF& stationPos,
        QObject* parent = nullptr
    );

    TaskType type() const override;
};

#endif // POTENTIOMETERTASK_H