#ifndef TASKPROGRESSBAR_H
#define TASKPROGRESSBAR_H

#include <QProgressBar>

class TaskProgressBar : public QProgressBar
{
    Q_OBJECT

public:
    explicit TaskProgressBar(QWidget* parent = nullptr);

    void updateProgress(double progress);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void setupUi();
};

#endif // TASKPROGRESSBAR_H