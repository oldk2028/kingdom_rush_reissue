#include "Map/Level5.h"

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

Level5::Level5(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level5::levelId() const
{
    return 5;
}

int Level5::startGold() const
{
    return 2520;
}

int Level5::startLife() const
{
    return 20;
}

QVector<QPointF> Level5::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(-62, 644),
        QPointF(180, 560),
        QPointF(380, 390),
        QPointF(520, 140),
        QPointF(600, -144)
    };
}

QVector<QVector<QVector<QPointF>>> Level5::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level5::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(40, 637)),
        mapToScene(QPointF(1140, 490)),
        mapToScene(QPointF(40, 450))
    };
}

void Level5::addOrnaments()
{


    constexpr qreal kDoorMapX = 670.0;
    constexpr qreal kDoorMapY = 850.0;

    m_door = addCenteredAnimation(m_scene,
                                  QStringLiteral("Stage5_door_break"),
                                  mapToScene(QPointF(kDoorMapX, kDoorMapY)),
                                  6,
                                  true);

    if (!m_door) {
        addCenteredSprite(m_scene,
                          QStringLiteral("Stage5_door_0001.png"),
                          mapToScene(QPointF(kDoorMapX, kDoorMapY)),
                          6);
    }
}

void Level5::addTerrains()
{
    addTerrain(QPointF(311, 712), 14);
    addTerrain(QPointF(687, 606), 3);
    addTerrain(QPointF(435, 550), 11);
    addTerrain(QPointF(300, 550), 12);
    addTerrain(QPointF(170, 550), 13);
    addTerrain(QPointF(858, 466), 1);
    addTerrain(QPointF(631, 474), 4);
    addTerrain(QPointF(558, 390), 8);
    addTerrain(QPointF(446, 373), 9);
    addTerrain(QPointF(316, 374), 10);
    addTerrain(QPointF(668, 343), 5);
    addTerrain(QPointF(747, 305), 6);
    addTerrain(QPointF(851, 290), 7);
}

void Level5::onWaveStarted(int waveIndex)
{
    if (waveIndex == 1) {
        playDoorBreak();
    }
}

int Level5::initialSpawnDelayForWave(int waveIndex) const
{

    return waveIndex == 1 ? 2500 : 1000;
}

void Level5::playDoorBreak()
{
    if (m_doorBreakStarted) {
        return;
    }

    m_doorBreakStarted = true;
    SoundManager::playStageDoorBreak();

    if (m_door) {
        m_door->setHoldLastFrame(true);
        m_door->start(false);
    }
}
