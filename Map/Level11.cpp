#include "Map/Level11.h"

#include "Map/LevelDataLoader.h"

Level11::Level11(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level11::levelId() const
{
    return 11;
}

int Level11::startGold() const
{
    return 9520;
}

int Level11::startLife() const
{
    return 20;
}

QVector<QPointF> Level11::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(343, 710),
        QPointF(878, 820),
        QPointF(1140, 750),
        QPointF(1100, 480),
        QPointF(700, 40)
    };
}

QVector<QVector<QVector<QPointF>>> Level11::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level11::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(343, 710)),
        mapToScene(QPointF(878, 820)),
        mapToScene(QPointF(1140, 750)),
        mapToScene(QPointF(1100, 480)),
        mapToScene(QPointF(700, 40))
    };
}

void Level11::addOrnaments()
{

}

void Level11::addTerrains()
{
    addTerrain(QPointF(850, 710), 1);
    addTerrain(QPointF(500, 610), 2);
    addTerrain(QPointF(220, 510), 3);
    addTerrain(QPointF(780, 540), 4);
    addTerrain(QPointF(930, 520), 5);
    addTerrain(QPointF(450, 440), 6);
    addTerrain(QPointF(250, 380), 7);
    addTerrain(QPointF(740, 350), 8);
    addTerrain(QPointF(940, 320), 9);
    addTerrain(QPointF(420, 250), 10);
}
