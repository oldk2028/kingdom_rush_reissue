#include "Tower/AdvancedTower/TotemTower.h"

#include "Bullet/RedTotem.h"
#include "Bullet/TotemAxe.h"
#include "Bullet/VioletTotem.h"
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

using namespace AdvancedTowerVisuals;

namespace
{
constexpr qreal kTotemScope = 200.0;
constexpr int kTotemBuildMoney = 550;
constexpr int kTotemForce = 24;
constexpr qreal kTotemAttackIntervalMs = 1000.0;
constexpr int kTotemCooldownMs = 5000;
constexpr int kTotemAxeFlightDurationMs = 500;
}

TotemTower::TotemTower(QGraphicsItem *parent)
    : BaseArrowTower(parent),
      m_eyesDown(nullptr),
      m_eyesTimer(nullptr),
      m_totemReady(true),
      m_totemCooldownTimerWasActiveBeforePause(false),
      m_totemCooldownRemainingMs(0)
{
    setTowerStats(TowerType::TotemTower,
                  5,
                  kTotemForce,
                  kTotemScope,
                  kTotemBuildMoney,
                  0,
                  kTotemAttackIntervalMs);

    setupArrowTowerVisual(frameOrFallback("TotemTower.png",
                                          QSize(104, 118),
                                          QColor(154, 86, 48),
                                          "TOT"));

    m_eyesDown = createLayer(this,
                             "TotemTower_EyesDown_0001.png",
                             QSize(32, 18),
                             QColor(170, 92, 45),
                             "E",
                             4,
                             QPointF(0.0, 25.0));
    restartEyesAnimation();

    m_totemCooldownTimer.setSingleShot(true);
    connect(&m_totemCooldownTimer, &QTimer::timeout,
            this, [this]() {
                m_totemReady = true;
                m_totemCooldownRemainingMs = 0;
            });
}

TotemTower::~TotemTower()
{
    stopTimer(m_eyesTimer);
    m_totemCooldownTimer.stop();
}

void TotemTower::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        m_totemCooldownTimerWasActiveBeforePause = m_totemCooldownTimer.isActive();
        if (m_totemCooldownTimerWasActiveBeforePause) {
            m_totemCooldownRemainingMs = qMax(1, m_totemCooldownTimer.remainingTime());
            m_totemCooldownTimer.stop();
        }

        stopTimer(m_eyesTimer);
        BaseTower::setPaused(true);
        return;
    }

    BaseTower::setPaused(false);
    restartEyesAnimation();

    if (m_totemCooldownTimerWasActiveBeforePause &&
        !m_totemReady &&
        m_totemCooldownRemainingMs > 0) {
        m_totemCooldownTimer.start(m_totemCooldownRemainingMs);
    }

    m_totemCooldownTimerWasActiveBeforePause = false;
}

void TotemTower::attackMonster(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower() || !scene()) {
        return;
    }

    const bool useLeftShooter = m_nextShotFromLeft;
    m_nextShotFromLeft = !m_nextShotFromLeft;

    if (m_totemReady) {
        castTotemsNear(monster);
    }

    shootTotemAxe(monster, useLeftShooter);
}

void TotemTower::shootTotemAxe(BaseMonster *monster, bool useLeftShooter)
{
    if (!monster || monster->isDead() || !scene()) {
        return;
    }

    const QPointF bulletLocalPos = useLeftShooter
                                       ? leftBulletStartLocalPos()
                                       : rightBulletStartLocalPos();

    const QPointF startScenePos = mapToScene(bulletLocalPos);
    const QPointF endScenePos = monster->centerPos();

    TotemAxe *axe = new TotemAxe();
    axe->setMaxForce(force());
    axe->setTarget(monster);
    axe->setZValue(85);
    axe->setFlightPath(startScenePos,
                       endScenePos,
                       kTotemAxeFlightDurationMs);

    scene()->addItem(axe);

    onShooterAttack(useLeftShooter, monster);
    axe->shoot();
}

void TotemTower::castTotemsNear(BaseMonster *monster)
{
    if (!monster || !scene()) {
        return;
    }

    const QPointF targetPos = monster->centerPos();

    SoundManager::playTotemSpirits();

    RedTotem *redTotem = new RedTotem();
    redTotem->setPos(targetPos + QPointF(20.0, 20.0));
    redTotem->setZValue(redTotem->pos().y() / 10.0 + 200.0);
    scene()->addItem(redTotem);
    redTotem->shoot();

    VioletTotem *violetTotem = new VioletTotem();
    violetTotem->setPos(targetPos - QPointF(20.0, 20.0));
    violetTotem->setZValue(violetTotem->pos().y() / 10.0 + 199.0);
    scene()->addItem(violetTotem);
    violetTotem->shoot();

    m_totemReady = false;
    m_totemCooldownRemainingMs = kTotemCooldownMs;
    if (!isPaused()) {
        m_totemCooldownTimer.start(kTotemCooldownMs);
    }
}

QPointF TotemTower::towerSceneCenter() const
{
    return terrain() ? terrain()->pos() : sceneBoundingRect().center();
}

void TotemTower::restartEyesAnimation()
{
    playRepeat(this, m_eyesDown, m_eyesTimer, "TotemTower_EyesDown");
}

QPixmap TotemTower::createShooterPixmap() const
{
    return frameOrFallback("TotemTower_Shooter_0001.png",
                           QSize(28, 32),
                           QColor(125, 80, 45),
                           "T");
}

QPointF TotemTower::leftShooterLocalPos() const
{
    return QPointF(-10.0, -28.0);
}

QPointF TotemTower::rightShooterLocalPos() const
{
    return QPointF(10.0, -28.0);
}

QPointF TotemTower::leftBulletStartLocalPos() const
{
    return QPointF(-10.0, -30.0);
}

QPointF TotemTower::rightBulletStartLocalPos() const
{
    return QPointF(10.0, -30.0);
}

QString TotemTower::shootAnimationName(bool targetAbove) const
{
    return targetAbove ? QStringLiteral("TotemTower_Shooter_up")
                       : QStringLiteral("TotemTower_Shooter_down");
}

QString TotemTower::idleShooterFrameName(bool targetAbove) const
{
    return targetAbove ? QStringLiteral("TotemTower_Shooter_0023.png")
                       : QStringLiteral("TotemTower_Shooter_0001.png");
}

void TotemTower::onShooterAttack(bool leftShooter, BaseMonster *monster)
{
    SoundManager::playTotemShot();
    BaseArrowTower::onShooterAttack(leftShooter, monster);
}
