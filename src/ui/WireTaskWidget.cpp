#include "ui/WireTaskWidget.h"

#include <QPainter>
#include <QLineF>
#include <QMouseEvent>
#include <QRandomGenerator>

#include <algorithm>


WireTaskWidget::WireTaskWidget(int wireCount,QWidget* parent)
    : TaskWidget(parent),
    m_wireCount(static_cast<int>(m_wireColors.size()))
{
    m_connected=QVector<bool>(m_wireCount,false);

    for(int i=0;i<m_wireCount;i++)
        m_order.append(i);

    do{
        std::shuffle(m_order.begin(),m_order.end(),*QRandomGenerator::global());
    }while(std::is_sorted(m_order.cbegin(),m_order.cend()));
}


QPointF WireTaskWidget::leftEnd(int i) const
{
    return {PLUG_TOP_OFFSET,PLUG_TOP_OFFSET+i*PLUG_STEP};
}

QPointF WireTaskWidget::rightEnd(int i) const
{
    return {width()-PLUG_RIGHT_OFFSET,PLUG_TOP_OFFSET+i*PLUG_STEP};
}

bool WireTaskWidget::allConnected() const
{
    for(int i=0;i<m_wireCount;i++){
        if(!m_connected[i])
            return false;
    }
    return true;
}

bool WireTaskWidget::near(const QPointF& a,const QPointF& b)
{
    return QLineF(a,b).length()<25.0;
}

void WireTaskWidget::drawPlug(QPainter& p, const QPointF& c,const QColor& color)
{
    p.setPen(QPen(Qt::black,2));
    p.setBrush(color);
    p.drawRect(QRectF(c.x()-PLUG_WIDTH/2,c.y()-PLUG_HEIGHT/2,PLUG_WIDTH,PLUG_HEIGHT));
}

void WireTaskWidget:: drawWire(QPainter& p,const QPointF& a,const QPointF& b,const QColor& color)
{
    p.setPen(QPen(color,WIRE_WIDTH,Qt::SolidLine,Qt::RoundCap));
    p.drawLine(a,b);
}

