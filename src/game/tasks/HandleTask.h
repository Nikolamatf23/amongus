#ifndef HANDLETASK_H
#define HANDLETASK_H

#include "game/Task.h"

class HandleTask : public Task
{
    Q_OBJECT

public:
    using Task::Task;

    TaskType type() const override;
};

#endif // HANDLETASK_H
