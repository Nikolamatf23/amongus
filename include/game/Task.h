#ifndef TASK_H
#define TASK_H


#include <QObject>
#include <QPointF>
#include <QString>

class QWidget;

class Task : public QObject
{
    Q_OBJECT

private:
    int     m_id;
    QString m_name;
    QPointF m_stationPos;
    bool    m_completed = false;

public:
    Task(int id,
         const QString& name,
         const QPointF& stationPos,
         QObject* parent = nullptr);
    ~Task() override = default;

    int     id() const;
    QString name() const;
    QPointF stationPos() const;

    bool isCompleted() const;

    void markCompleted();

    virtual QWidget* createWidget() = 0;

signals:
    void completed(int taskId);


};

#endif