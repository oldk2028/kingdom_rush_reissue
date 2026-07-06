    #include "Map/Level7.h"

    #include "Data/SpriteFrameCache.h"
    #include "Map/LevelDataLoader.h"

    #include <QGraphicsPixmapItem>
    #include <QGraphicsScene>
    #include <QPixmap>

    Level7::Level7(QGraphicsScene *scene, QObject *parent)
        : BaseMap(scene, parent)
    {
    }

    int Level7::levelId() const
    {
        return 7;
    }

    int Level7::startGold() const
    {
        return 3000;
    }

    int Level7::startLife() const
    {
        return 20;
    }

    QVector<QPointF> Level7::createMainPath() const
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

    QVector<QVector<QVector<QPointF>>> Level7::createAllPaths() const
    {
        QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

        if (!paths.isEmpty()) {
            return paths;
        }

        return BaseMap::createAllPaths();
    }

    QVector<QPointF> Level7::createWaveFlagLocations() const
    {
        return {
            mapToScene(QPointF(1160, 340)),
        mapToScene(QPointF(1160, 680))
        };
    }

    void Level7::addOrnaments()
    {
    SpriteFrameCache *cache = SpriteFrameCache::instance();
if (cache && cache->contains(QStringLiteral("Stage6_Bridge_0001.png"))) {
    const QPixmap pixmap = cache->frame(QStringLiteral("Stage6_Bridge_0001.png"));
    if (!pixmap.isNull()) {
        QGraphicsPixmapItem *bridge = m_scene->addPixmap(pixmap);
        bridge->setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
        bridge->setPos(mapToScene(QPointF(760, 670)));


        bridge->setZValue(mapToScene(QPointF(760, 670)).y() / 10.0 - 2.0);
        bridge->setTransformationMode(Qt::SmoothTransformation);
    }
}
    }

    void Level7::addTerrains()
    {
        addTerrain(QPointF(325, 770), 1);
    addTerrain(QPointF(535, 765), 2);
    addTerrain(QPointF(410, 600), 3);
    addTerrain(QPointF(570, 600), 4);
    addTerrain(QPointF(930, 600), 5);
    addTerrain(QPointF(290, 460), 6);
    addTerrain(QPointF(475, 355), 7);
    addTerrain(QPointF(685, 420), 8);
    addTerrain(QPointF(920, 420), 9);
    addTerrain(QPointF(630, 220), 10);
    }
