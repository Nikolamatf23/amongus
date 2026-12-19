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
    QPointF emergencyButtonPos() const;   // Vraća centar stola sa hitnim dugmetom.
    QVector<TaskStation> taskStations() const; // Vraća pozicije stanica za zadatke.


    inline static const QVector<QPointF> VENT_POSITIONS{
        {1962, 414}, {2684, 755}, {2684, 568}, {2267, 759},
        {2285, 1194}, {1846, 948}, {2090, 783}, {1095, 841},
        {766, 1146}, {931, 785}, {423, 790}, {360, 564},
        {761, 260}, {1057, 636}
    };

    struct VentRoom {
        QString name;
        int ventIndex;
        QPointF buttonPos;
    };

    inline static const QVector<VentRoom> VENT_ROOMS{
        {"Cafeteria", 0, {1656, 440}},
        {"Navigation", 1, {2748, 775}},
        {"Shields", 4, {2273, 1215}},
        {"Admin", 5, {1975, 945}},
        {"Electrical", 7, {1189, 1050}},
        {"Lower Engine", 8, {648, 1150}},
        {"Security", 9, {891, 770}},
        {"Reactor", 10, {389, 780}},
        {"Upper Engine", 12, {648, 450}},
        {"MedBay", 13, {1148, 665}}
    };
private:
    QPixmap m_background;           // Slika mape koju igrač vidi.
    QImage m_mask;                  // Maska prohodnosti. Belo je prohodno, crno je prepreka.
    QVector<QPointF> m_spawnPoints;  // Početne pozicije igrača.
    QPointF m_emergencyPos;               // Centar stola sa hitnim dugmetom.
    QVector<TaskStation> m_stations;     // Pozicije stanica za zadatke.
};

#endif
