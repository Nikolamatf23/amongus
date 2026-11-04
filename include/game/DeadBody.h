#ifndef DEAD_BODY_H
#define DEAD_BODY_H


#include <QPointF>

class DeadBody
{
private:
    int m_victimId;
    QPointF m_pos;

public:
    DeadBody(int victimId,const QPointF& pos);

    int victimId() const;
    QPointF pos() const;
};


#endif