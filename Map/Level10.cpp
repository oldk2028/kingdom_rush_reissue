#include "Map/Level10.h"

#include "Data/SpriteFrameCache.h"
#include "Map/LevelDataLoader.h"
#include "Monster/BaseMonster.h"
#include "Sprite/EffectAnimationItem.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>

namespace
{
constexpr qreal kTempleDoorMapX = 635.0;
constexpr qreal kTempleDoorMapY = 880.0;
constexpr qreal kTempleTowerMapX = 635.0;
constexpr qreal kTempleTowerMapY = 510.0;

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

Level10::Level10(QGraphicsScene *scene, QObject *parent)
    : BaseMap(scene, parent)
{
}

int Level10::levelId() const
{
    return 10;
}

int Level10::startGold() const
{
    return 9520;
}

int Level10::startLife() const
{
    return 20;
}

QVector<QPointF> Level10::createMainPath() const
{
    QVector<QPointF> path = LevelDataLoader::loadPath(levelId(), 0, 0);

    if (!path.isEmpty()) {
        return path;
    }

    return {
        QPointF(590, 1000),
        QPointF(520, 700),
        QPointF(400, 470),
        QPointF(180, 420),
        QPointF(-120, 285)
    };
}

QVector<QVector<QVector<QPointF>>> Level10::createAllPaths() const
{
    QVector<QVector<QVector<QPointF>>> paths = LevelDataLoader::loadPaths(levelId());

    if (!paths.isEmpty()) {
        return paths;
    }

    return BaseMap::createAllPaths();
}

QVector<QPointF> Level10::createWaveFlagLocations() const
{
    return {
        mapToScene(QPointF(610, 710)),
        mapToScene(QPointF(650, 710))
    };
}

void Level10::addOrnaments()
{
    addCenteredSprite(m_scene,
                      QStringLiteral("Stage10_Dark.png"),
                      mapToScene(QPointF(kTempleDoorMapX, kTempleDoorMapY)),
                      100);

    m_templeTower = addCenteredAnimation(m_scene,
                                         QStringLiteral("Stage10_tower"),
                                         mapToScene(QPointF(kTempleTowerMapX, kTempleTowerMapY)),
                                         100,
                                         true);

    if (!m_templeTower) {
        addCenteredSprite(m_scene,
                          QStringLiteral("Stage10_Tower_0001.png"),
                          mapToScene(QPointF(kTempleTowerMapX, kTempleTowerMapY)),
                          100);
    }
}

void Level10::addTerrains()
{
    addTerrain(QPointF(184, 330), 1);
    addTerrain(QPointF(251, 410), 2);
    addTerrain(QPointF(247, 566), 3);
    addTerrain(QPointF(345, 630), 4);
    addTerrain(QPointF(381, 540), 5);
    addTerrain(QPointF(450, 450), 6);
    addTerrain(QPointF(414, 320), 7);
    addTerrain(QPointF(1014, 560), 8);
    addTerrain(QPointF(890, 550), 9);
    addTerrain(QPointF(816, 450), 10);
    addTerrain(QPointF(820, 380), 11);
    addTerrain(QPointF(916, 280), 12);
    addTerrain(QPointF(740, 280), 13);
    addTerrain(QPointF(1016, 410), 14);
}

void Level10::onWaveStarted(int waveIndex)
{
    if (waveIndex != 0) {
        return;
    }

    playTempleTowerRise();



    if (!m_bossSpawnedFromHook && !waveDataContainsBoss()) {
        m_bossSpawnedFromHook = true;
        spawnMonsterByTypeOnPath(static_cast<int>(MonsterType::BossCanibal), 0, 0, false);
    }
}

void Level10::playTempleTowerRise()
{
    if (m_templeTowerPlayed) {
        return;
    }

    m_templeTowerPlayed = true;

    if (!m_templeTower) {
        return;
    }

    m_templeTower->setHoldLastFrame(true);
    m_templeTower->start(false);
}

bool Level10::waveDataContainsBoss() const
{
    const int bossCanibalType = static_cast<int>(MonsterType::BossCanibal);
    const int legacyBossType = static_cast<int>(MonsterType::Efreeti);

    for (const MonsterWave &wave : m_waveVector) {
        for (const MonsterSpawnBatch &batch : wave) {
            for (const MonsterSpawnRequest &request : batch) {
                if (request.type == bossCanibalType || request.type == legacyBossType) {
                    return true;
                }
            }
        }
    }

    return false;
}
