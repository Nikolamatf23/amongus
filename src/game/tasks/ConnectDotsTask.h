#ifndef CONNECTDOTSTASK_H
#define CONNECTDOTSTASK_H

#include "game/Task.h"

class ConnectDotsTask : public Task
{
    Q_OBJECT

public:
    static constexpr int DOT_COUNT = 7;

    ConnectDotsTask(int id,
                    const QString& name,
                    const QPointF& stationPos,
                    QObject* parent = nullptr);

    TaskType type() const override;
};

#endif // CONNECTDOTSTASK_H