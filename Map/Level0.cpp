#include "Level0.h"

#include "Data/SpriteFrameCache.h"
#include "Map/LevelDataLoader.h"

#include <QDebug>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>

namespace
{
QVector<QPointF> loadLevel0Path(int roadIndex, int pathIndex)
{
    return LevelDataLoader::loadPath(0, roadIndex, pathIndex);
}

QVector<QVector<QVector<QPointF>>> loadLevel0Paths()
{
    return LevelDataLoader::loadPaths(0);
}

void addCenteredSprite(QGraphicsScene *scene,
                       const QString &frameName,
                       const QPointF &pos,
                       qreal zValue)
{
    if (!scene) {
        return;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (!cache->contains(frameName)) {
        qWarning() << "Level0: missing ornament frame" << frameName;
        return;
    }

    const QPixmap pixmap = cache->frame(frameName);

    if (pixmap.isNull()) {
        return;
    }

    QGraphicsPixmapItem *item = scene->addPixmap(pixmap);
    item->setOffset(-pixmap.width() / 2.0,
                    -pixmap.height() / 2.0);
    item->setPos(pos);
    item->setZValue(zValue);
}
}

Level0::Level0(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level0::levelId() const
{
    return 0;
}

int Level0::startGold() const
{
    return 500;
}

int Level0::startLife() const
{
    return 20;
}

QVector<QPointF> Level0::createMainPath() const
{
    QVector<QPointF> path = loadLevel0Path(0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(1160, 545),
        QPointF(1030, 545),
        QPointF(930, 500),
        QPointF(800, 480),
        QPointF(675, 445),
        QPointF(520, 445),
        QPointF(475, 530),
        QPointF(320, 540),
        QPointF(160, 430),
        QPointF(0, 430)
    };
}

QVector<QVector<QVector<QPointF>>> Level0::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = loadLevel0Paths();

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level0::createWaveFlagLocations() const
{

    return {
        mapToScene(QPointF(1160, 545)),
        mapToScene(QPointF(1160, 505))
    };
}

void Level0::addOrnaments()
{
    addCenteredSprite(m_scene,
                      QStringLiteral("Stage1_Hammer.png"),
                      mapToScene(QPointF(593, 547)),
                      5);

    addCenteredSprite(m_scene,
                      QStringLiteral("Stage1_OverWall.png"),
                      mapToScene(QPointF(19, 583)),
                      999);
}

void Level0::addTerrains()
{

    addTerrain(QPointF(600, 780), 1);
    addTerrain(QPointF(520, 445), 2);
    addTerrain(QPointF(675, 445), 3);
    addTerrain(QPointF(520, 610), 4);
    addTerrain(QPointF(675, 610), 5);
    addTerrain(QPointF(475, 530), 6);
    addTerrain(QPointF(720, 530), 7);
    addTerrain(QPointF(600, 270), 8);
    addTerrain(QPointF(320, 690), 9);
    addTerrain(QPointF(320, 340), 10);
}
