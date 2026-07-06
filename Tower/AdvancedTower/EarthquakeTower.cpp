#include "Tower/AdvancedTower/EarthquakeTower.h"

#include "Bullet/Drill.h"
#include "Bullet/EarthquakeSmoke.h"
#include "Bullet/Lava.h"
#include "Data/GameManager.h"
#include "Data/SoundManager.h"
#include "Monster/BaseMonster.h"
#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"
#include "Tower/Terrain.h"

#include <QColor>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QLineF>
#include <QPointF>
#include <QSize>
#include <QTimer>
#include <QtGlobal>

using namespace AdvancedTowerVisuals;

namespace
{
constexpr int kEarthquakeDamage = 60;
constexpr int kLavaDamage = 100;
constexpr qreal kEarthquakeScope = 220.0;
constexpr int kEarthquakeBuildMoney = 550;
constexpr int kEarthquakeAttackIntervalMs = 2500;
constexpr int kImpactDelayMs = 1000;
constexpr int kGroundSlowDurationMs = 2000;
constexpr qreal kGroundSlowReduction = 5.0;
}

EarthquakeTower::EarthquakeTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_operation(nullptr),
      m_glow(nullptr),
      m_hitDecal(nullptr),
      m_light(nullptr),
      m_operationTimer(nullptr),
      m_glowTimer(nullptr),
      m_lightTimer(nullptr),
      m_attackCount(0),
      m_pendingLavaStrike(false)
{
    setTowerStats(TowerType::EarthquakeTower,
                  4,
                  kEarthquakeDamage,
                  kEarthquakeScope,
                  kEarthquakeBuildMoney,
                  0,
                  kEarthquakeAttackIntervalMs);

    QPixmap transparent(132, 132);
    transparent.fill(Qt::transparent);
    setPixmap(transparent);
    setOffset(-transparent.width() / 2.0,
              -transparent.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setShapeMode(QGraphicsPixmapItem::BoundingRectShape);

    createLayer(this,
                "terrain_specials_0004.png",
                QSize(128, 128),
                QColor(120, 80, 50),
                "T",
                -1);

    createLayer(this,
                "EarthquakeTower_Base.png",
                QSize(128, 128),
                QColor(140, 70, 45),
                "D",
                1);

    m_operation = createLayer(this,
                              "EarthquakeTower_0001.png",
                              QSize(128, 128),
                              QColor(140, 70, 45),
                              "DWA",
                              2);

    m_glow = createLayer(this,
                         "EarthquakeTower_Glow_0001.png",
                         QSize(128, 128),
                         QColor(230, 95, 45),
                         "G",
                         3,
                         QPointF(0.0, -40.0));
    m_glow->setVisible(false);

    m_hitDecal = createLayer(this,
                             "EarthquakeTower_HitDecal3.png",
                             QSize(128, 128),
                             QColor(100, 70, 60),
                             "H",
                             0);
    m_hitDecal->setVisible(false);

    m_light = createLayer(this,
                          "EarthquakeTower_lights_0001.png",
                          QSize(128, 128),
                          QColor(245, 205, 80),
                          "L",
                          5);

    m_shootTimer.setInterval(kEarthquakeAttackIntervalMs);
    connect(&m_shootTimer, &QTimer::timeout,
            this, &EarthquakeTower::shootTick);

    m_impactTimer.setSingleShot(true);
    connect(&m_impactTimer, &QTimer::timeout,
            this, &EarthquakeTower::resolveImpact);

    m_hideHitDecalTimer.setSingleShot(true);
    connect(&m_hideHitDecalTimer, &QTimer::timeout,
            this, [this]() {
                if (m_hitDecal) {
                    m_hitDecal->setVisible(false);
                    m_hitDecal->setScale(1.0);
                }
            });

    m_hideGlowTimer.setSingleShot(true);
    connect(&m_hideGlowTimer, &QTimer::timeout,
            this, [this]() {
                if (m_glow) {
                    m_glow->setVisible(false);
                }
            });
}

EarthquakeTower::~EarthquakeTower()
{
    m_shootTimer.stop();
    m_impactTimer.stop();
    m_hideHitDecalTimer.stop();
    m_hideGlowTimer.stop();
    stopTimer(m_operationTimer);
    stopTimer(m_glowTimer);
    stopTimer(m_lightTimer);
}

void EarthquakeTower::activateImmediately()
{
    BaseTower::activateImmediately();



    stopAttackTimer();

    if (!isPaused()) {
        m_shootTimer.start(kEarthquakeAttackIntervalMs);
    }
}

void EarthquakeTower::removeTower()
{
    m_shootTimer.stop();
    m_impactTimer.stop();
    m_hideHitDecalTimer.stop();
    m_hideGlowTimer.stop();
    stopTimer(m_operationTimer);
    stopTimer(m_glowTimer);
    stopTimer(m_lightTimer);
    BaseTower::removeTower();
}

void EarthquakeTower::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        m_shootTimer.stop();
        m_impactTimer.stop();
        m_hideHitDecalTimer.stop();
        m_hideGlowTimer.stop();
        stopTimer(m_operationTimer);
        stopTimer(m_glowTimer);
        stopTimer(m_lightTimer);
        BaseTower::setPaused(true);
        return;
    }

    BaseTower::setPaused(false);
    stopAttackTimer();

    if (isBuilt()) {
        m_shootTimer.start(kEarthquakeAttackIntervalMs);
    }
}

bool EarthquakeTower::canAttackMonster(BaseMonster *monster) const
{
    return BaseTower::canAttackMonster(monster) &&
           monster &&
           monster->canBeBlockedBySoldier();
}

void EarthquakeTower::attackMonster(BaseMonster *monster)
{
    Q_UNUSED(monster);


}

void EarthquakeTower::shootTick()
{
    if (isPaused() || !isBuilt() || !scene()) {
        return;
    }

    BaseMonster *target = nearestGroundMonsterInScope();

    if (target && !target->isDead()) {
        ++m_attackCount;
        const bool lavaStrike = (m_attackCount >= 3);
        if (lavaStrike) {
            m_attackCount = 0;
        }

        beginImpact(lavaStrike);
        return;
    }

    if (hasAnyGroundMonster()) {
        startDrill();
    }
}

BaseMonster *EarthquakeTower::nearestGroundMonsterInScope() const
{
    BaseMonster *nearestMonster = nullptr;
    qreal nearestDistance = scope();

    const QPointF center = towerSceneCenter();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
            continue;
        }

        const qreal distance = QLineF(center, monster->centerPos()).length();
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestMonster = monster;
        }
    }

    return nearestMonster;
}

bool EarthquakeTower::hasAnyGroundMonster() const
{
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (monster && !monster->isDead() && monster->canBeBlockedBySoldier()) {
            return true;
        }
    }

    return false;
}

void EarthquakeTower::beginImpact(bool lavaStrike)
{
    m_pendingLavaStrike = lavaStrike;

    if (lavaStrike) {
        SoundManager::playEarthquakeLava();
    } else {
        SoundManager::playEarthquakeHit();
    }

    playOnce(this,
             m_operation,
             m_operationTimer,
             "EarthquakeTower_operation_down",
             "EarthquakeTower_0025.png");

    m_impactTimer.start(kImpactDelayMs);
}

void EarthquakeTower::resolveImpact()
{
    if (isPaused() || !scene()) {
        return;
    }

    if (m_pendingLavaStrike) {
        playLava();
        attackGroundMonsters(kLavaDamage);
    } else {
        playSmoke();
        attackGroundMonsters(kEarthquakeDamage);
    }

    playHitDecal();

    playOnce(this,
             m_operation,
             m_operationTimer,
             "EarthquakeTower_operation_up",
             "EarthquakeTower_0001.png");
}

void EarthquakeTower::attackGroundMonsters(int damage)
{
    const QPointF center = towerSceneCenter();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
            continue;
        }

        if (QLineF(center, monster->centerPos()).length() <= scope()) {
            monster->applySlow(kGroundSlowDurationMs, kGroundSlowReduction);
            monster->takeDirectDamage(damage);
        }
    }
}

void EarthquakeTower::playHitDecal()
{
    if (!m_hitDecal) {
        return;
    }

    m_hitDecal->setVisible(true);
    m_hitDecal->setScale(3.5);
    m_hideHitDecalTimer.start(500);
}

void EarthquakeTower::playSmoke()
{
    if (!scene()) {
        return;
    }

    EarthquakeSmoke *smoke = new EarthquakeSmoke();
    smoke->setPos(towerSceneCenter());
    smoke->setZValue(towerSceneCenter().y() / 10.0 + 210.0);
    scene()->addItem(smoke);
    smoke->shoot();
}

void EarthquakeTower::playLava()
{
    if (!scene()) {
        return;
    }

    Lava *lava = new Lava();
    lava->setPos(towerSceneCenter() + QPointF(0.0, 20.0));
    lava->setZValue(towerSceneCenter().y() / 10.0 + 220.0);
    scene()->addItem(lava);
    lava->shoot();

    if (m_glow) {
        m_glow->setVisible(true);
        playRepeat(this,
                   m_glow,
                   m_glowTimer,
                   "EarthquakeTower_glow");
        m_hideGlowTimer.start(3000);
    }
}

void EarthquakeTower::startDrill()
{
    if (!scene()) {
        return;
    }

    SoundManager::playEarthquakeDrillIn();

    playOnce(this,
             m_operation,
             m_operationTimer,
             "EarthquakeTower_drilling",
             "EarthquakeTower_0001.png");

    playRepeat(this,
               m_light,
               m_lightTimer,
               "EarthquakeTower_light");

    Drill *drill = new Drill();
    scene()->addItem(drill);
    drill->shoot();
}

QPointF EarthquakeTower::towerSceneCenter() const
{
    return terrain() ? terrain()->pos() : sceneBoundingRect().center();
}
