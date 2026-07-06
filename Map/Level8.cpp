#include "Map/Level8.h"

#include "Data/SpriteFrameCache.h"
#include "Map/LevelDataLoader.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>

Level8::Level8(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level8::levelId() const
{
    return 8;
}

int Level8::startGold() const
{
    return 2500;
}

int Level8::startLife() const
{
    return 20;
}

QVector<QPointF> Level8::createMainPath() const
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

QVector<QVector<QVector<QPointF>>> Level8::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level8::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(526, 960)),
    mapToScene(QPointF(40, 540)),
    mapToScene(QPointF(1140, 530))
    };
}

void Level8::addOrnaments()
{

}

void Level8::addTerrains()
{
    addTerrain(QPointF(500, 760), 1);
addTerrain(QPointF(400, 730), 2);
addTerrain(QPointF(245, 620), 3);
addTerrain(QPointF(485, 570), 4);
addTerrain(QPointF(675, 600), 5);
addTerrain(QPointF(540, 460), 6);
addTerrain(QPointF(290, 430), 7);
addTerrain(QPointF(750, 350), 8);
addTerrain(QPointF(645, 510), 9);
addTerrain(QPointF(540, 230), 10);
}
