#include "ui/TaskWidget.h"
#include "game/Task.h"
#include "game/tasks/WireTask.h"
#include "ui/WireTaskWidget.h"
#include "ui/ColorButtonTaskWidget.h"
#include "ui/ConnectDotsTaskWidget.h"
#include "ui/FuelTaskWidget.h"


TaskWidget::TaskWidget(QWidget* parent)
    : QWidget(parent)
{

}


TaskWidget* TaskWidget::create(const Task& task,QWidget* parent)
{

    switch(task.type()){
    case TaskType::WireTask:
        return new WireTaskWidget(WireTask::WIRE_COUNT, parent);
        case TaskType::ColorButtonTask:
            return new ColorButtonTaskWidget(parent);
    case TaskType::ConnectDotsTask:
        return new ConnectDotsTaskWidget(parent);
    case TaskType::FuelTask:
        return new FuelTaskWidget(parent);
    }

    return nullptr;
}
