#include "Map/Level12.h"

#include "Map/LevelDataLoader.h"

Level12::Level12(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level12::levelId() const
{
    return 12;
}

int Level12::startGold() const
{
    return 9520;
}

int Level12::startLife() const
{
    return 20;
}

QVector<QPointF> Level12::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(450, 800),
        QPointF(40, 300),
        QPointF(1091, 710)
    };
}

QVector<QVector<QVector<QPointF>>> Level12::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level12::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(450, 800)),
        mapToScene(QPointF(40, 300)),
        mapToScene(QPointF(1091, 710))
    };
}

void Level12::addOrnaments()
{

}

void Level12::addTerrains()
{
    addTerrain(QPointF(230, 630), 1);
    addTerrain(QPointF(320, 630), 2);
    addTerrain(QPointF(436, 630), 3);
    addTerrain(QPointF(518, 690), 4);
    addTerrain(QPointF(589, 603), 5);
    addTerrain(QPointF(363, 440), 6);
    addTerrain(QPointF(502, 420), 7);
    addTerrain(QPointF(270, 320), 8);
    addTerrain(QPointF(510, 230), 9);
    addTerrain(QPointF(677, 290), 10);
    addTerrain(QPointF(890, 160), 11);
    addTerrain(QPointF(922, 330), 12);
    addTerrain(QPointF(715, 450), 13);
    addTerrain(QPointF(792, 520), 14);
    addTerrain(QPointF(967, 520), 15);
}
