#include "ui/TaskWidget.h"
#include "game/Task.h"
// #include "game/tasks/WireTask.h"


TaskWidget::TaskWidget(QWidget* parent)
    : QWidget(parent)
{

}


TaskWidget* create(const Task& task,QWidget* parent)
{

    // switch(task.type()){
    // case TaskType::WireTask:
    //     // TODO pravi se wiretask widget

    // }

    return nullptr;
}