#ifndef GAME_MAP_H
#define GAME_MAP_H

#include "game/TaskStation.h"
#include <QImage>
#include <QPixmap>
#include <QPointF>
#include <QSize>
#include <QString>
#include <QVector>

class GameMap
{
public:
    bool load(const QString& backgroundPath, const QString& maskPath); // Učitava pozadinu i masku. Vraća true ako uspe.
    bool isWalkable(const QPointF& pos, double radius) const;          // Proverava da li igrač datog poluprečnika staje na poziciju.

    QPixmap background() const;           // Vraća sliku mape za prikaz.
    QSize size() const;                    // Vraća širinu i visinu mape.
    QVector<QPointF> spawnPoints() const;  // Vraća početne pozicije igrača.
    QVector<TaskStation> taskStations() const; // Vraća pozicije stanica za zadatke.

    inline static const QVector<QPointF> VENT_POSITIONS{
        {1779, 120}, {2283, 404}, {2745, 673}, {2277, 1147},
        {1860, 1267}, {1576, 1336}, {1849, 799}, {1210, 1076},
        {636, 1146}, {393, 678}, {869, 780}, {607, 462},
        {1122, 589}
    };
private:
    QPixmap m_background;           // Slika mape koju igrač vidi.
    QImage m_mask;                  // Maska prohodnosti. Belo je prohodno, crno je prepreka.
    QVector<QPointF> m_spawnPoints;  // Početne pozicije igrača.
    QVector<TaskStation> m_stations;     // Pozicije stanica za zadatke.
};

#endif
