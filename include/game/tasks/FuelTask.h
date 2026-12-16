#ifndef FUELTASK_H
#define FUELTASK_H

#include "game/Task.h"

class FuelTask : public Task
{
public:
    using Task::Task;

    TaskType type() const override;
};

#endif
