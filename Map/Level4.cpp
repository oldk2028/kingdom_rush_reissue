#include "Map/Level4.h"

#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Map/LevelDataLoader.h"
#include "Sprite/EffectAnimationItem.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>

namespace
{
QGraphicsPixmapItem *addCenteredSprite(QGraphicsScene *scene,
                                       const QString &frameName,
                                       const QPointF &position,
                                       qreal zValue)
{
    if (!scene) {
        return nullptr;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache || !cache->contains(frameName)) {
        return nullptr;
    }

    const QPixmap pixmap = cache->frame(frameName);
    if (pixmap.isNull()) {
        return nullptr;
    }

    QGraphicsPixmapItem *item = scene->addPixmap(pixmap);
    item->setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    item->setPos(position);
    item->setZValue(zValue);
    item->setTransformationMode(Qt::SmoothTransformation);
    return item;
}

EffectAnimationItem *addCenteredAnimation(QGraphicsScene *scene,
                                          const QString &animationName,
                                          const QPointF &position,
                                          qreal zValue,
                                          bool holdLastFrame)
{
    if (!scene) {
        return nullptr;
    }

    EffectAnimationItem *item = new EffectAnimationItem(animationName);
    if (!item->isValid()) {
        delete item;
        return nullptr;
    }

    item->setPos(position);
    item->setZValue(zValue);
    item->setHoldLastFrame(holdLastFrame);
    scene->addItem(item);
    return item;
}
}

Level4::Level4(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level4::levelId() const
{
    return 4;
}

int Level4::startGold() const
{
    return 1520;
}

int Level4::startLife() const
{
    return 20;
}

QVector<QPointF> Level4::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(865, 860),
        QPointF(700, 710),
        QPointF(520, 520),
        QPointF(260, 370),
        QPointF(-65, 260)
    };
}

QVector<QVector<QVector<QPointF>>> Level4::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level4::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(700, 767)),
        mapToScene(QPointF(740, 767))
    };
}

void Level4::addOrnaments()
{


    constexpr qreal kShipDoorMapX = 730.0;
    constexpr qreal kShipDoorMapY = 820.0;

    m_shipDoor = addCenteredAnimation(m_scene,
                                      QStringLiteral("Stage4_ship_door"),
                                      mapToScene(QPointF(kShipDoorMapX, kShipDoorMapY)),
                                      2,
                                      true);

    if (!m_shipDoor) {
        addCenteredSprite(m_scene,
                          QStringLiteral("Stage4_ShipDoor_0001.png"),
                          mapToScene(QPointF(kShipDoorMapX, kShipDoorMapY)),
                          2);
    }
}

void Level4::addTerrains()
{
    addTerrain(QPointF(690, 654), 1);
    addTerrain(QPointF(471, 642), 5);
    addTerrain(QPointF(650, 574), 2);
    addTerrain(QPointF(452, 554), 6);
    addTerrain(QPointF(225, 510), 13);
    addTerrain(QPointF(471, 475), 7);
    addTerrain(QPointF(725, 456), 3);
    addTerrain(QPointF(950, 422), 4);
    addTerrain(QPointF(250, 420), 14);
    addTerrain(QPointF(506, 405), 8);
    addTerrain(QPointF(295, 340), 15);
    addTerrain(QPointF(162, 334), 16);
    addTerrain(QPointF(556, 330), 9);
    addTerrain(QPointF(830, 295), 10);
    addTerrain(QPointF(615, 265), 11);
    addTerrain(QPointF(550, 210), 12);
}

void Level4::onWaveStarted(int waveIndex)
{
    if (waveIndex == 0) {
        openShipDoor();
    }
}

void Level4::openShipDoor()
{
    if (m_shipDoorOpened) {
        return;
    }

    m_shipDoorOpened = true;
    SoundManager::playShipOpen();

    if (m_shipDoor) {
        m_shipDoor->setHoldLastFrame(true);
        m_shipDoor->start(false);
    }
}
