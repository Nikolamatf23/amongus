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
    setFixedSize(420, 340);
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

void WireTaskWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.fillRect(rect(), QColor(40, 44, 52));
    p.setPen(QPen(QColor(90, 95, 105), 6));
    p.drawRect(rect().adjusted(3, 3, -3, -3));


    // konektori
    for(int i=0;i<m_wireCount;i++){
        drawPlug(p,leftEnd(i),m_wireColors[i]);
        drawPlug(p,rightEnd(i),m_wireColors[m_order[i]]);
    }

    // spojene zice

    for(int i=0;i<m_wireCount;i++){
        if(m_connected[i])
            drawWire(p,leftEnd(i),rightEnd(m_order.indexOf(i)),m_wireColors[i]);
    }

    // u slucaju da se neka zica vuce

    if(m_dragging>=0){
        drawWire(p,leftEnd(m_dragging),m_mouse,m_wireColors[m_dragging]);
    }


    // postavljanje info teksta

    p.setPen(QPen(Qt::white,2));
    QFont f=font();
    f.setPointSize(12);
    f.setBold(true);
    p.setFont(f);

    p.drawText(QRect(0, height() - 40, width(), 30), Qt::AlignCenter,
               m_solved ? QStringLiteral("Gotovo!")
                        : QStringLiteral("Spoji zice iste boje"));


}

void WireTaskWidget::mousePressEvent(QMouseEvent* e)
{
    // ne pipati ako je reseno
    if(m_solved)
        return;

    for(int i=0;i<m_wireCount;i++){
        if(!m_connected[i] && near(e->position(),leftEnd(i))){
            m_dragging=i;
            m_mouse=e->position();
            update();
            return;
        }
    }
}

void WireTaskWidget::mouseMoveEvent(QMouseEvent* e)
{
    if(m_dragging>=0){
        m_mouse=e->position();
        update();
    }
}

void WireTaskWidget::mouseReleaseEvent(QMouseEvent* e)
{
    if (m_dragging < 0) {
        return;
    }
    for (int slot = 0; slot < m_wireCount; ++slot) {
        if (near(e->position(), rightEnd(slot)) && m_order[slot] == m_dragging) {
            m_connected[m_dragging] = true;
            break;
        }
    }
    m_dragging = -1;
    update();

    if (!m_solved && allConnected()) {
        m_solved = true;
        update();
        emit solved();
    }
}

