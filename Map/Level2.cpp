#include "Map/Level2.h"

#include "Map/LevelDataLoader.h"

Level2::Level2(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level2::levelId() const
{
    return 2;
}

int Level2::startGold() const
{
    return 1300;
}

int Level2::startLife() const
{
    return 20;
}

QVector<QPointF> Level2::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(655, 1090),
        QPointF(620, 820),
        QPointF(500, 620),
        QPointF(260, 520),
        QPointF(-65, 455)
    };
}

QVector<QVector<QVector<QPointF>>> Level2::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level2::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(678, 950)),
        mapToScene(QPointF(1160, 270))
    };
}

void Level2::addOrnaments()
{
}

void Level2::addTerrains()
{
    addTerrain(QPointF(700, 730), 14);
    addTerrain(QPointF(580, 660), 12);
    addTerrain(QPointF(700, 660), 13);
    addTerrain(QPointF(430, 650), 11);
    addTerrain(QPointF(280, 550), 2);
    addTerrain(QPointF(160, 530), 1);
    addTerrain(QPointF(620, 470), 7);
    addTerrain(QPointF(720, 470), 8);
    addTerrain(QPointF(520, 460), 6);
    addTerrain(QPointF(440, 420), 5);
    addTerrain(QPointF(960, 380), 10);
    addTerrain(QPointF(850, 370), 9);
    addTerrain(QPointF(620, 300), 4);
}
