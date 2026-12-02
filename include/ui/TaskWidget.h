#ifndef TASKWIDGET_H
#define TASKWIDGET_H

#include<QWidget>

class Task;

class TaskWidget : public QWidget
{
    Q_OBJECT;

public:
    explicit TaskWidget(QWidget* parent=nullptr);
    ~TaskWidget() override = default;

    static TaskWidget* create(const Task& task,QWidget* parent);

signals:
    void solved();

};

#endif // TASKWIDGET_H
