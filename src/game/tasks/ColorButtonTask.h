#ifndef COLORBUTTONTASK_H
#define COLORBUTTONTASK_H

#include "game/Task.h"

class ColorButtonTask : public Task
{
    Q_OBJECT

public:
    ColorButtonTask(int id,
                    const QString& name,
                    const QPointF& stationPos,
                    QObject* parent = nullptr);

    TaskType type() const override;
};

#endif // COLORBUTTONTASK_H