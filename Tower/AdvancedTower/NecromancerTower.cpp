#include "Tower/AdvancedTower/NecromancerTower.h"

#include "Bullet/NecrBolt.h"
#include "Data/SoundManager.h"
#include "Monster/BaseMonster.h"
#include "Soldier/DeathKnight.h"
#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"
#include "Tower/Terrain.h"

#include <QGraphicsScene>
#include <QTimer>

using namespace AdvancedTowerVisuals;

namespace
{
constexpr int kNecromancerForce = 80;
constexpr qreal kNecromancerScope = 220.0;
constexpr int kNecromancerBuildMoney = 730;
constexpr qreal kNecromancerAttackIntervalMs = 2000.0;
constexpr int kNecromancerBoltFlightMs = 500;
constexpr int kDeathKnightCureIntervalMs = 10000;
}

NecromancerTower::NecromancerTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_shooter(nullptr),
      m_glow(nullptr),
      m_effect(nullptr),
      m_shooterTimer(nullptr),
      m_effectTimer(nullptr),
      m_deathKnight(nullptr),
      m_deathKnightRallyPoint(0.0, -40.0),
      m_cureTimerWasActiveBeforePause(false)
{
    setTowerStats(TowerType::NecromancerTower,
                  5,
                  kNecromancerForce,
                  kNecromancerScope,
                  kNecromancerBuildMoney,
                  0,
                  kNecromancerAttackIntervalMs);

    const QPixmap basePixmap = frameOrFallback("NecromancerTower.png",
                                               QSize(110, 120),
                                               QColor(70, 65, 105),
                                               "NEC");
    setPixmap(basePixmap);
    setOffset(-basePixmap.width() / 2.0, -basePixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);

    m_shooter = createLayer(this,
                            "NecomancerMage_0001.png",
                            QSize(44, 64),
                            QColor(70, 65, 105),
                            "N",
                            3,
                            QPointF(4.0, -38.0));

    m_glow = createLayer(this,
                         "NecromancerTowerGlow.png",
                         QSize(84, 84),
                         QColor(80, 180, 120),
                         "G",
                         2,
                         QPointF(0.0, 5.0));
    m_glow->setVisible(false);

    m_effect = createLayer(this,
                           "NecromancerTowerEffect_0001.png",
                           QSize(80, 80),
                           QColor(80, 180, 120),
                           "FX",
                           4,
                           QPointF(0.0, -10.0));
    playRepeat(this, m_effect, m_effectTimer, "NecromancerTower_Effect");

    m_cureTimer.setInterval(kDeathKnightCureIntervalMs);
    connect(&m_cureTimer, &QTimer::timeout,
            this, &NecromancerTower::cureDeathKnight);
}

NecromancerTower::~NecromancerTower()
{
    m_cureTimer.stop();
    stopTimer(m_shooterTimer);
    stopTimer(m_effectTimer);
    removeDeathKnight();
}

void NecromancerTower::activateImmediately()
{
    BaseTower::activateImmediately();

    if (!m_deathKnight) {
        createDeathKnight(m_deathKnightRallyPoint);
    }

    if (!isPaused() && !m_cureTimer.isActive()) {
        m_cureTimer.start(kDeathKnightCureIntervalMs);
    }
}

void NecromancerTower::removeTower()
{
    m_cureTimer.stop();
    stopTimer(m_shooterTimer);
    stopTimer(m_effectTimer);
    removeDeathKnight();
    BaseTower::removeTower();
}

void NecromancerTower::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        m_cureTimerWasActiveBeforePause = m_cureTimer.isActive();
        m_cureTimer.stop();
        stopTimer(m_shooterTimer);
    }

    BaseTower::setPaused(paused);

    if (m_deathKnight) {
        m_deathKnight->setPaused(paused);
    }

    if (!paused) {
        if (m_effect) {
            playRepeat(this, m_effect, m_effectTimer, "NecromancerTower_Effect");
        }

        if (m_cureTimerWasActiveBeforePause && !m_cureTimer.isActive()) {
            m_cureTimer.start(kDeathKnightCureIntervalMs);
        }

        m_cureTimerWasActiveBeforePause = false;
    }
}

void NecromancerTower::setRallyPoint(const QPointF &scenePoint)
{
    m_deathKnightRallyPoint = parentItem()
                                  ? parentItem()->mapFromScene(scenePoint)
                                  : mapFromScene(scenePoint);

    if (m_deathKnight && !m_deathKnight->isDead()) {
        m_deathKnight->setRallyPoint(scenePoint);
    }
}

void NecromancerTower::attackMonster(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower() || !scene()) {
        return;
    }

    const QPointF startScenePos = mapToScene(QPointF(10.0, -45.0));
    const QPointF targetScenePos = monster->centerPos();
    const bool targetAbove = targetScenePos.y() < startScenePos.y();

    SoundManager::playNecromancerShot();
    playOnce(this,
             m_shooter,
             m_shooterTimer,
             targetAbove ? "NecomancerMage_shoot_up" : "NecomancerMage_shoot_down",
             targetAbove ? "NecomancerMage_0002.png" : "NecomancerMage_0003.png");

    showGlowBriefly();

    NecrBolt *bolt = new NecrBolt();
    bolt->setMaxForce(force());
    bolt->setTarget(monster);
    bolt->setFixedPath(startScenePos,
                       targetScenePos,
                       kNecromancerBoltFlightMs);
    bolt->setZValue(95);
    scene()->addItem(bolt);
    bolt->shoot();
}

void NecromancerTower::createDeathKnight(const QPointF &localPoint)
{
    removeDeathKnight();

    DeathKnight *deathKnight = new DeathKnight(localPoint, this);
    deathKnight->setZValue(12.0);
    deathKnight->startBirth();

    if (isPaused()) {
        deathKnight->setPaused(true);
    }

    m_deathKnight = deathKnight;
}

void NecromancerTower::removeDeathKnight()
{
    if (!m_deathKnight) {
        return;
    }

    DeathKnight *deathKnight = m_deathKnight.data();
    m_deathKnight = nullptr;

    if (deathKnight) {
        deathKnight->removeSoldier();
    }
}

void NecromancerTower::cureDeathKnight()
{
    if (!m_deathKnight || m_deathKnight->isDead()) {
        createDeathKnight(m_deathKnightRallyPoint);
        return;
    }

    if (m_deathKnight->isWaiting()) {
        m_deathKnight->healToFull();
    }
}

void NecromancerTower::showGlowBriefly()
{
    if (!m_glow) {
        return;
    }

    m_glow->setVisible(true);
    QTimer::singleShot(500, this, [this]() {
        if (m_glow) {
            m_glow->setVisible(false);
        }
    });
}
