#include "game/Task.h"

#include "game/tasks/WireTask.h"
#include "game/tasks/ColorButtonTask.h"
#include "game/tasks/ConnectDotsTask.h"
#include "game/tasks/FuelTask.h"
#include "game/tasks/PotentiometerTask.h"
#include "game/tasks/HandleTask.h"
#include "game/tasks/DataTask.h"

Task::Task(
    int id,
    const QString& name,
    const QPointF& stationPos,
    QObject* parent
)
    : QObject(parent)
    , m_id(id)
    , m_name(name)
    , m_stationPos(stationPos)
{
}

int Task::id() const
{
    return m_id;
}

QString Task::name() const
{
    return m_name;
}

QPointF Task::stationPos() const
{
    return m_stationPos;
}

bool Task::isCompleted() const
{
    return m_completed;
}

void Task::markCompleted()
{
    m_completed = true;
}

Task* Task::create(
    TaskType type,
    int id,
    const QString& name,
    const QPointF& stationPos,
    QObject* parent
)
{
    switch (type)
    {
        case TaskType::WireTask:
            return new WireTask(
                id, name, stationPos, parent
            );

        case TaskType::ColorButtonTask:
            return new ColorButtonTask(
                id, name, stationPos, parent
            );

        case TaskType::ConnectDotsTask:
            return new ConnectDotsTask(
                id, name, stationPos, parent
            );

        case TaskType::FuelTask:
            return new FuelTask(
                id, name, stationPos, parent
            );

        case TaskType::PotentiometerTask:
            return new PotentiometerTask(
                id, name, stationPos, parent
            );

        case TaskType::HandleTask:
            return new HandleTask(
                id, name, stationPos, parent
            );

        case TaskType::DataTask:
            return new DataTask(
                id, name, stationPos, parent
            );
    }

    return nullptr;
}

QString Task::typeToString(TaskType type)
{
    switch (type)
    {
        case TaskType::WireTask:
            return QStringLiteral("WireTask");

        case TaskType::ColorButtonTask:
            return QStringLiteral("ColorButtonTask");

        case TaskType::ConnectDotsTask:
            return QStringLiteral("ConnectDotsTask");

        case TaskType::FuelTask:
            return QStringLiteral("FuelTask");

        case TaskType::PotentiometerTask:
            return QStringLiteral("PotentiometerTask");

        case TaskType::HandleTask:
            return QStringLiteral("HandleTask");

        case TaskType::DataTask:
            return QStringLiteral("DataTask");
    }

    return QString();
}

bool Task::typeFromString(
    const QString& text,
    TaskType& out
)
{
    if (text == QLatin1String("WireTask"))
    {
        out = TaskType::WireTask;
        return true;
    }

    if (text == QLatin1String("ColorButtonTask"))
    {
        out = TaskType::ColorButtonTask;
        return true;
    }

    if (text == QLatin1String("ConnectDotsTask"))
    {
        out = TaskType::ConnectDotsTask;
        return true;
    }

    if (text == QLatin1String("FuelTask"))
    {
        out = TaskType::FuelTask;
        return true;
    }

    if (text == QLatin1String("PotentiometerTask"))
    {
        out = TaskType::PotentiometerTask;
        return true;
    }

    if (text == QLatin1String("HandleTask"))
    {
        out = TaskType::HandleTask;
        return true;
    }

    if (text == QLatin1String("DataTask"))
    {
        out = TaskType::DataTask;
        return true;
    }

    return false;
}