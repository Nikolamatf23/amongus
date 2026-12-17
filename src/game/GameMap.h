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
        {670, 430}, {400, 680}, {610, 1120}, {880, 610},
        {1120, 600}, {1180, 1010}, {1900, 360}, {1520, 1210},
        {1850, 940}, {2270, 260}, {2100, 610}, {2740, 680},
        {2280, 1160}, {1860, 1280}
    };
private:
    QPixmap m_background;           // Slika mape koju igrač vidi.
    QImage m_mask;                  // Maska prohodnosti. Belo je prohodno, crno je prepreka.
    QVector<QPointF> m_spawnPoints;  // Početne pozicije igrača.
    QVector<TaskStation> m_stations;     // Pozicije stanica za zadatke.
};

#endif
