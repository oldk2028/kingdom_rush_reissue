#include "Tower/AdvancedTower/ArchMageTower.h"

#include "Bullet/ArchMageBolt.h"
#include "Bullet/Twister.h"
#include "Data/SoundManager.h"
#include "Monster/BaseMonster.h"
#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"
#include "Tower/Terrain.h"

#include <QColor>
#include <QGraphicsScene>
#include <QPointF>
#include <QSize>

using namespace AdvancedTowerVisuals;

namespace
{
constexpr qreal kArchMageScope = 220.0;
constexpr int kArchMageBuildMoney = 730;
constexpr int kArchMageForce = 80;
constexpr int kArchMageDelayBoltForce = 100;
constexpr qreal kArchMageAttackIntervalMs = 2000.0;

constexpr int kPrechargeIntervalMs = 2000;
constexpr int kTwisterIntervalMs = 7000;
constexpr int kBoltFlightDurationMs = 500;
constexpr int kDelayBoltChargeDurationMs = 1500;
}

ArchMageTower::ArchMageTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_shooter(nullptr),
      m_shooterTimer(nullptr)
{
    setTowerStats(TowerType::ArchMageTower,
                  4,
                  kArchMageForce,
                  kArchMageScope,
                  kArchMageBuildMoney,
                  0,
                  kArchMageAttackIntervalMs);

    m_delayBolts.fill(nullptr);

    const QPixmap basePixmap = frameOrFallback("ArchMageTower.png",
                                               QSize(110, 120),
                                               QColor(88, 90, 180),
                                               "ARC");
    setPixmap(basePixmap);
    setOffset(-basePixmap.width() / 2.0, -basePixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);

    m_shooter = createLayer(this,
                            "ArchMageGuy_0001.png",
                            QSize(40, 62),
                            QColor(100, 100, 185),
                            "A",
                            3,
                            QPointF(4.0, -38.0));

    m_prechargeTimer.setInterval(kPrechargeIntervalMs);
    connect(&m_prechargeTimer, &QTimer::timeout,
            this, [this]() {
                if (!m_isBuilt || isPaused() || !scene()) {
                    return;
                }

                if (!findNearestMonster()) {
                    buildDelayBolt();
                }
            });

    m_twisterTimer.setInterval(kTwisterIntervalMs);
    connect(&m_twisterTimer, &QTimer::timeout,
            this, [this]() {
                if (!m_isBuilt || isPaused() || !scene()) {
                    return;
                }

                BaseMonster *monster = findNearestMonster();
                if (monster) {
                    castTwisterAt(monster);
                }
            });
}

ArchMageTower::~ArchMageTower()
{
    stopSkillTimers();
    stopTimer(m_shooterTimer);
    clearDelayBolts();
}

void ArchMageTower::activateImmediately()
{
    BaseTower::activateImmediately();
    startSkillTimers();
}

void ArchMageTower::removeTower()
{
    stopSkillTimers();
    stopTimer(m_shooterTimer);
    clearDelayBolts();
    BaseTower::removeTower();
}

void ArchMageTower::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        stopSkillTimers();
        stopTimer(m_shooterTimer);
        BaseTower::setPaused(true);
        return;
    }

    BaseTower::setPaused(false);
    startSkillTimers();
}

void ArchMageTower::attackMonster(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower() || !scene()) {
        return;
    }

    const QPointF startScenePos = boltStartScenePos();
    const QPointF targetScenePos = monster->centerPos();
    const bool targetAbove = targetScenePos.y() < startScenePos.y();

    SoundManager::playArchmageShot();
    playOnce(this,
             m_shooter,
             m_shooterTimer,
             targetAbove ? "ArchMageGuy_up" : "ArchMageGuy_down",
             targetAbove ? "ArchMageGuy_0001.png" : "ArchMageGuy_0002.png");

    shootDelayBoltsAt(monster, targetScenePos);

    ArchMageBolt *bolt = new ArchMageBolt();
    bolt->setMaxForce(force());
    bolt->setTarget(monster);
    bolt->setFixedPath(startScenePos,
                       targetScenePos,
                       kBoltFlightDurationMs);
    bolt->setZValue(96);
    scene()->addItem(bolt);
    bolt->shoot();
}

void ArchMageTower::buildDelayBolt()
{
    if (!scene()) {
        return;
    }

    for (int i = 0; i < static_cast<int>(m_delayBolts.size()); ++i) {
        if (m_delayBolts.at(i)) {
            continue;
        }

        SoundManager::playArchmagePrecharge();
        playOnce(this,
                 m_shooter,
                 m_shooterTimer,
                 "ArchMageGuy_up",
                 "ArchMageGuy_0001.png");

        ArchMageBolt *bolt = new ArchMageBolt();
        bolt->setMaxForce(kArchMageDelayBoltForce);
        bolt->setPos(chargeStartScenePos());
        bolt->setZValue(97 + i);
        scene()->addItem(bolt);
        bolt->moveToChargePosition(chargeTargetScenePos(i),
                                   kDelayBoltChargeDurationMs);

        m_delayBolts[i] = bolt;
        return;
    }
}

void ArchMageTower::shootDelayBoltsAt(BaseMonster *monster,
                                      const QPointF &targetScenePos)
{
    if (!monster || !scene()) {
        return;
    }

    for (QPointer<ArchMageBolt> &boltPointer : m_delayBolts) {
        ArchMageBolt *bolt = boltPointer.data();
        if (!bolt) {
            continue;
        }

        bolt->setTarget(monster);
        bolt->setFixedPath(bolt->scenePos(),
                           targetScenePos,
                           kBoltFlightDurationMs);
        bolt->shoot();
        boltPointer = nullptr;
    }
}

void ArchMageTower::castTwisterAt(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower() || !scene()) {
        return;
    }

    Twister *twister = new Twister();
    twister->setMaxForce(force());
    twister->setPos(monster->centerPos());
    twister->setZValue(twister->pos().y() / 10.0 + 240.0);
    scene()->addItem(twister);
    twister->shoot();
}

void ArchMageTower::clearDelayBolts()
{
    for (QPointer<ArchMageBolt> &boltPointer : m_delayBolts) {
        ArchMageBolt *bolt = boltPointer.data();
        if (!bolt) {
            continue;
        }

        if (bolt->scene()) {
            bolt->scene()->removeItem(bolt);
        }

        bolt->deleteLater();
        boltPointer = nullptr;
    }
}

void ArchMageTower::startSkillTimers()
{
    if (!m_isBuilt || isPaused()) {
        return;
    }

    if (!m_prechargeTimer.isActive()) {
        m_prechargeTimer.start(kPrechargeIntervalMs);
    }

    if (!m_twisterTimer.isActive()) {
        m_twisterTimer.start(kTwisterIntervalMs);
    }
}

void ArchMageTower::stopSkillTimers()
{
    m_prechargeTimer.stop();
    m_twisterTimer.stop();
}

QPointF ArchMageTower::boltStartScenePos() const
{
    return mapToScene(QPointF(8.0, -52.0));
}

QPointF ArchMageTower::chargeStartScenePos() const
{
    return mapToScene(QPointF(-10.0, -50.0));
}

QPointF ArchMageTower::chargeTargetScenePos(int index) const
{
    const qreal x = 20.0 * index - 20.0;
    const qreal y = (index == 1) ? -75.0 : -65.0;
    return mapToScene(QPointF(x, y));
}
