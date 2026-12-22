#ifndef DATATASK_H
#define DATATASK_H

#include "game/Task.h"

class DataTask : public Task
{
    Q_OBJECT

public:
    using Task::Task;

    TaskType type() const override;
};

#endif // DATATASK_H
