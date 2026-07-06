#include "Map/Level3.h"

#include "Map/LevelDataLoader.h"

Level3::Level3(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level3::levelId() const
{
    return 3;
}

int Level3::startGold() const
{
    return 900;
}

int Level3::startLife() const
{
    return 20;
}

QVector<QPointF> Level3::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(-102, 246),
        QPointF(180, 300),
        QPointF(360, 500),
        QPointF(500, 760),
        QPointF(559, 1090)
    };
}

QVector<QVector<QVector<QPointF>>> Level3::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level3::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(40, 243)),
        mapToScene(QPointF(1139, 200))
    };
}

void Level3::addOrnaments()
{
}

void Level3::addTerrains()
{
    addTerrain(QPointF(880, 520), 15);
    addTerrain(QPointF(865, 284), 5);
    addTerrain(QPointF(836, 450), 13);
    addTerrain(QPointF(745, 530), 14);
    addTerrain(QPointF(710, 407), 12);
    addTerrain(QPointF(660, 818), 1);
    addTerrain(QPointF(599, 716), 4);
    addTerrain(QPointF(597, 350), 11);
    addTerrain(QPointF(545, 520), 8);
    addTerrain(QPointF(449, 713), 3);
    addTerrain(QPointF(460, 344), 10);
    addTerrain(QPointF(395, 518), 7);
    addTerrain(QPointF(348, 713), 2);
    addTerrain(QPointF(324, 340), 9);
    addTerrain(QPointF(281, 517), 6);
}
