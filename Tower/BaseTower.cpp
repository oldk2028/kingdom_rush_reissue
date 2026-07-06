#include "Tower/BaseTower.h"

#include "Data/GameManager.h"
#include "Data/SoundManager.h"
#include "Monster/BaseMonster.h"
#include "Sprite/BuildProgressItem.h"
#include "Sprite/EffectAnimationItem.h"
#include "Tower/Terrain.h"

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <limits>

namespace
{
constexpr int kPrototypeBuildDurationMs = 500;
}

BaseTower::BaseTower(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_towerType(TowerType::ArcherLevel1),
    m_level(1),
    m_force(0),
    m_scope(0.0),
    m_buildMoney(0),
    m_updateMoney(0),
    m_attackIntervalMs(1000.0),
    m_isBuilt(false),
    m_terrain(nullptr),
    m_isBuilding(false),
    m_paused(false),
    m_attackTimerWasActiveBeforePause(false),
    m_buildTimerWasActiveBeforePause(false),
    m_buildProgressItem(nullptr)
{
    connect(&m_attackTimer, &QTimer::timeout,
            this, &BaseTower::tryAttack);

    m_buildTimer.setSingleShot(true);
    connect(&m_buildTimer, &QTimer::timeout,
            this, &BaseTower::finishBuilding);

    setAcceptedMouseButtons(Qt::NoButton);
}

BaseTower::~BaseTower()
{
    stopAttackTimer();
    closeBuildProgressItem();
}

Terrain *BaseTower::terrain() const
{
    return m_terrain;
}

void BaseTower::setTerrain(Terrain *terrain)
{
    m_terrain = terrain;
}

TowerType BaseTower::towerType() const
{
    return m_towerType;
}

int BaseTower::level() const
{
    return m_level;
}

int BaseTower::force() const
{
    return m_force;
}

qreal BaseTower::scope() const
{
    return m_scope;
}

int BaseTower::buildMoney() const
{
    return m_buildMoney;
}

int BaseTower::updateMoney() const
{
    return m_updateMoney;
}

qreal BaseTower::attackIntervalMs() const
{
    return m_attackIntervalMs;
}

bool BaseTower::isPaused() const
{
    return m_paused;
}

bool BaseTower::isBuilt() const
{
    return m_isBuilt;
}

bool BaseTower::isBuilding() const
{
    return m_isBuilding;
}

void BaseTower::setTowerStats(TowerType towerType,
                              int level,
                              int force,
                              qreal scope,
                              int buildMoney,
                              int updateMoney,
                              qreal attackIntervalMs)
{
    m_towerType = towerType;
    m_level = level;
    m_force = force;
    m_scope = scope;
    m_buildMoney = buildMoney;
    m_updateMoney = updateMoney;
    m_attackIntervalMs = attackIntervalMs;
}

void BaseTower::buildTower()
{
    if (m_isBuilt || m_isBuilding) {
        return;
    }

    m_isBuilding = true;
    m_isBuilt = false;

    stopAttackTimer();
    setAcceptedMouseButtons(Qt::NoButton);



    setVisible(false);
    showBuildProgressItem();

    if (!m_paused) {
        m_buildTimer.start(kPrototypeBuildDurationMs);
    }
}

void BaseTower::activateImmediately()
{
    m_buildTimer.stop();
    closeBuildProgressItem();

    m_isBuilding = false;
    m_isBuilt = true;

    setVisible(true);
    setAcceptedMouseButtons(m_paused ? Qt::NoButton : Qt::LeftButton);
    if (!m_paused) {
        startAttackTimer();
    }
    playReadySound();

    emit buildFinished(this);
}

void BaseTower::finishBuilding()
{
    if (!m_isBuilding) {
        return;
    }

    activateImmediately();



    playEffect("build_smoke",
               QPointF(0.0, -22.0),
               zValue() + 40.0);
}

void BaseTower::upgradeTower()
{
}

void BaseTower::sellTower()
{

    playEffect("sell_smoke",
               QPointF(0.0, -18.0),
               zValue() + 50.0);

    emit sold(this);
    removeTower();
}

void BaseTower::removeTower()
{
    m_buildTimer.stop();
    stopAttackTimer();
    closeBuildProgressItem();

    m_isBuilding = false;
    m_isBuilt = false;

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}

void BaseTower::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_attackTimerWasActiveBeforePause = m_attackTimer.isActive();
        m_buildTimerWasActiveBeforePause = m_buildTimer.isActive();
        m_attackTimer.stop();
        m_buildTimer.stop();
        if (m_buildProgressItem) {
            m_buildProgressItem->stop();
        }
        setAcceptedMouseButtons(Qt::NoButton);
        return;
    }

    setAcceptedMouseButtons(m_isBuilt ? Qt::LeftButton : Qt::NoButton);

    if (m_isBuilding && m_buildTimerWasActiveBeforePause) {
        if (m_buildProgressItem) {
            m_buildProgressItem->start(kPrototypeBuildDurationMs);
        }
        m_buildTimer.start(kPrototypeBuildDurationMs);
    }

    if (m_isBuilt && m_attackTimerWasActiveBeforePause) {
        startAttackTimer();
    }
}

QString BaseTower::constructingFrameName() const
{
    switch (m_towerType) {
    case TowerType::ArtilleryLevel1:
    case TowerType::ArtilleryLevel2:
    case TowerType::ArtilleryLevel3:
    case TowerType::EarthquakeTower:
    case TowerType::MechsTower:
        return "tower_constructing_0001.png";

    case TowerType::BarracksLevel1:
    case TowerType::BarracksLevel2:
    case TowerType::BarracksLevel3:
    case TowerType::AssassinTower:
    case TowerType::TemplarTower:
        return "tower_constructing_0002.png";

    case TowerType::MageLevel1:
    case TowerType::MageLevel2:
    case TowerType::MageLevel3:
    case TowerType::NecromancerTower:
    case TowerType::ArchMageTower:
        return "tower_constructing_0003.png";

    case TowerType::ArcherLevel1:
    case TowerType::ArcherLevel2:
    case TowerType::ArcherLevel3:
    case TowerType::CrossbowHunter:
    case TowerType::TotemTower:
    default:
        return "tower_constructing_0004.png";
    }
}

void BaseTower::playReadySound() const
{
    switch (m_towerType) {
    case TowerType::ArcherLevel1:
        SoundManager::playArcherReady();
        break;
    case TowerType::ArcherLevel2:
        SoundManager::playArcher2Ready();
        break;
    case TowerType::ArcherLevel3:
        SoundManager::playArcher3Ready();
        break;
    case TowerType::CrossbowHunter:
        SoundManager::playCrossbowReady();
        break;
    case TowerType::TotemTower:
        SoundManager::playTotemReady();
        break;

    case TowerType::MageLevel1:
        SoundManager::playMageTowerReady();
        break;
    case TowerType::MageLevel2:
        SoundManager::playMageTower2Ready();
        break;
    case TowerType::MageLevel3:
        SoundManager::playMageTower3Ready();
        break;
    case TowerType::NecromancerTower:
        SoundManager::playNecromancerReady();
        break;
    case TowerType::ArchMageTower:
        SoundManager::playArchmageReady();
        break;

    case TowerType::ArtilleryLevel1:
        SoundManager::playArtilleryReady();
        break;
    case TowerType::ArtilleryLevel2:
        SoundManager::playArtillery2Ready();
        break;
    case TowerType::ArtilleryLevel3:
        SoundManager::playArtillery3Ready();
        break;
    case TowerType::EarthquakeTower:
        SoundManager::playEarthquakeReady();
        break;
    case TowerType::MechsTower:
        SoundManager::playMechaReady();
        break;

    case TowerType::BarracksLevel1:
        SoundManager::playBarrackReady();
        break;
    case TowerType::BarracksLevel2:
        SoundManager::playBarrack2Ready();
        break;
    case TowerType::BarracksLevel3:
        SoundManager::playBarrack3Ready();
        break;
    case TowerType::AssassinTower:
        SoundManager::playAssassinReady();
        break;
    case TowerType::TemplarTower:
        SoundManager::playBarrack3Ready();
        break;

    default:
        break;
    }
}

void BaseTower::startAttackTimer()
{
    if (m_attackIntervalMs <= 0.0) {
        return;
    }

    if (!m_attackTimer.isActive()) {
        m_attackTimer.start(static_cast<int>(m_attackIntervalMs));
    }
}

void BaseTower::stopAttackTimer()
{
    if (m_attackTimer.isActive()) {
        m_attackTimer.stop();
    }
}

BaseMonster *BaseTower::findNearestMonster() const
{
    BaseMonster *nearestMonster = nullptr;
    qreal nearestDistance = std::numeric_limits<qreal>::max();

    const QPointF towerCenter = m_terrain
                                    ? m_terrain->pos()
                                    : sceneBoundingRect().center();

    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead()) {
            continue;
        }

        if (!canAttackMonster(monster)) {
            continue;
        }

        const qreal distance = QLineF(towerCenter, monster->centerPos()).length();

        if (distance <= m_scope && distance < nearestDistance) {
            nearestDistance = distance;
            nearestMonster = monster;
        }
    }

    return nearestMonster;
}

bool BaseTower::canAttackMonster(BaseMonster *monster) const
{
    return monster && !monster->isDead() && monster->canBeTargetedByTower();
}

void BaseTower::tryAttack()
{
    if (m_paused || !m_isBuilt) {
        return;
    }

    BaseMonster *monster = findNearestMonster();

    if (!monster) {
        return;
    }

    attackMonster(monster);
}

void BaseTower::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked(this);
        event->accept();
        return;
    }

    QGraphicsPixmapItem::mousePressEvent(event);
}

void BaseTower::showBuildProgressItem()
{
    if (!scene()) {
        return;
    }

    closeBuildProgressItem();

    BuildProgressItem *progressItem =
        new BuildProgressItem(constructingFrameName());

    if (!progressItem->isValid()) {
        delete progressItem;
        return;
    }



    progressItem->setPos(scenePos());
    progressItem->setZValue(zValue() + 30.0);

    scene()->addItem(progressItem);
    progressItem->start(kPrototypeBuildDurationMs);

    m_buildProgressItem = progressItem;
}

void BaseTower::closeBuildProgressItem()
{
    if (!m_buildProgressItem) {
        return;
    }

    m_buildProgressItem->stop();

    if (m_buildProgressItem->scene()) {
        m_buildProgressItem->scene()->removeItem(m_buildProgressItem);
    }

    m_buildProgressItem->deleteLater();
    m_buildProgressItem = nullptr;
}

void BaseTower::playEffect(const QString &animationName,
                           const QPointF &sceneOffset,
                           qreal effectZValue) const
{
    if (!scene()) {
        return;
    }

    EffectAnimationItem *effect = new EffectAnimationItem(animationName);

    if (!effect->isValid()) {
        delete effect;
        return;
    }

    const QPointF baseScenePos = m_terrain
                                     ? m_terrain->pos()
                                     : sceneBoundingRect().center();

    effect->setPos(baseScenePos + sceneOffset);
    effect->setZValue(effectZValue);

    scene()->addItem(effect);
    effect->start(true);
}
