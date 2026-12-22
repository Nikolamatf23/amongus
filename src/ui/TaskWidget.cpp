#include "ui/TaskWidget.h"

#include "game/Task.h"
#include "game/tasks/WireTask.h"
#include "game/tasks/PotentiometerTask.h"

#include "ui/WireTaskWidget.h"
#include "ui/ColorButtonTaskWidget.h"
#include "ui/ConnectDotsTaskWidget.h"
#include "ui/FuelTaskWidget.h"
#include "ui/PotentiometerTaskWidget.h"
#include "ui/HandleTaskWidget.h"
#include "ui/DataTaskWidget.h"

TaskWidget::TaskWidget(QWidget* parent)
    : QWidget(parent)
{
}

TaskWidget* TaskWidget::create(
    const Task& task,
    QWidget* parent
)
{
    switch (task.type())
    {
    case TaskType::WireTask:
        return new WireTaskWidget(
            WireTask::WIRE_COUNT,
            parent
        );

    case TaskType::ColorButtonTask:
        return new ColorButtonTaskWidget(parent);

    case TaskType::ConnectDotsTask:
        return new ConnectDotsTaskWidget(parent);

    case TaskType::FuelTask:
        return new FuelTaskWidget(parent);

    case TaskType::PotentiometerTask:
        return new PotentiometerTaskWidget(
            PotentiometerTask::DIAL_COUNT,
            parent
        );

    case TaskType::HandleTask:
        return new HandleTaskWidget(parent);

    case TaskType::DataTask:
        return new DataTaskWidget(parent);
    }

    return nullptr;
}