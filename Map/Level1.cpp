#include "Map/Level1.h"

#include "Map/LevelDataLoader.h"

Level1::Level1(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level1::levelId() const
{
    return 1;
}

int Level1::startGold() const
{
    return 820;
}

int Level1::startLife() const
{
    return 20;
}

QVector<QPointF> Level1::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }


    return {
        QPointF(980, 40),
        QPointF(830, 180),
        QPointF(700, 250),
        QPointF(590, 300),
        QPointF(540, 460),
        QPointF(535, 620),
        QPointF(610, 820)
    };
}

QVector<QVector<QVector<QPointF>>> Level1::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level1::createWaveFlagLocations() const
{

    return {
        mapToScene(QPointF(980, 40)),
        mapToScene(QPointF(40, 270))
    };
}

void Level1::addOrnaments()
{

}

void Level1::addTerrains()
{

    addTerrain(QPointF(610, 820), 1);
    addTerrain(QPointF(340, 750), 13);
    addTerrain(QPointF(650, 650), 12);
    addTerrain(QPointF(535, 620), 3);
    addTerrain(QPointF(540, 560), 10);
    addTerrain(QPointF(590, 460), 7);
    addTerrain(QPointF(310, 440), 9);
    addTerrain(QPointF(900, 440), 6);
    addTerrain(QPointF(380, 360), 2);
    addTerrain(QPointF(250, 360), 8);
    addTerrain(QPointF(590, 300), 4);
    addTerrain(QPointF(920, 260), 5);
    addTerrain(QPointF(530, 220), 11);
}
