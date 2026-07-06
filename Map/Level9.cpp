#include "Map/Level9.h"

#include "Map/LevelDataLoader.h"

Level9::Level9(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level9::levelId() const
{
    return 9;
}

int Level9::startGold() const
{
    return 3000;
}

int Level9::startLife() const
{
    return 20;
}

QVector<QPointF> Level9::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(830, 960),
        QPointF(600, 700),
        QPointF(430, 470),
        QPointF(260, 260),
        QPointF(-60, 150)
    };
}

QVector<QVector<QVector<QPointF>>> Level9::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level9::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(830, 960)),
        mapToScene(QPointF(1140, 300))
    };
}

void Level9::addOrnaments()
{

}

void Level9::addTerrains()
{
    addTerrain(QPointF(650, 800), 1);
    addTerrain(QPointF(435, 735), 2);
    addTerrain(QPointF(815, 690), 3);
    addTerrain(QPointF(180, 610), 4);
    addTerrain(QPointF(440, 620), 5);
    addTerrain(QPointF(350, 520), 6);
    addTerrain(QPointF(290, 350), 7);
    addTerrain(QPointF(460, 410), 8);
    addTerrain(QPointF(790, 320), 9);
    addTerrain(QPointF(470, 240), 10);
}
