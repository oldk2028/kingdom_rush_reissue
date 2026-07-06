#include "Map/Level13.h"

#include "Map/LevelDataLoader.h"

Level13::Level13(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level13::levelId() const
{
    return 13;
}

int Level13::startGold() const
{
    return 9520;
}

int Level13::startLife() const
{
    return 20;
}

QVector<QPointF> Level13::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(980, 40),
        QPointF(40, 270)
    };
}

QVector<QVector<QVector<QPointF>>> Level13::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level13::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(980, 40)),
        mapToScene(QPointF(40, 270))
    };
}

void Level13::addOrnaments()
{

}

void Level13::addTerrains()
{

}
