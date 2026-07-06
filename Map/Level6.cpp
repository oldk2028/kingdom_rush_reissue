#include "Map/Level6.h"

#include "Data/SpriteFrameCache.h"
#include "Map/LevelDataLoader.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>

Level6::Level6(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level6::levelId() const
{
    return 6;
}

int Level6::startGold() const
{
    return 1900;
}

int Level6::startLife() const
{
    return 20;
}

QVector<QPointF> Level6::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(0, 0),
        QPointF(1200, 1000)
    };
}

QVector<QVector<QVector<QPointF>>> Level6::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level6::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(40, 360)),
    mapToScene(QPointF(40, 610)),
    mapToScene(QPointF(756, 940)),
    mapToScene(QPointF(1145, 560))
    };
}

void Level6::addOrnaments()
{

}

void Level6::addTerrains()
{
    addTerrain(QPointF(350, 690), 1);
addTerrain(QPointF(815, 750), 2);
addTerrain(QPointF(275, 510), 3);
addTerrain(QPointF(670, 520), 4);
addTerrain(QPointF(960, 575), 5);
addTerrain(QPointF(750, 450), 6);
addTerrain(QPointF(535, 350), 7);
addTerrain(QPointF(820, 380), 8);
addTerrain(QPointF(1080, 370), 9);
addTerrain(QPointF(810, 190), 10);
}
