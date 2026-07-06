#include "Tower/AdvancedTower/CrossbowHunterTower.h"

#include "Bullet/Arrow.h"
#include "Data/SoundManager.h"
#include "Monster/BaseMonster.h"
#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"

#include <QColor>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPointF>
#include <QSize>

using namespace AdvancedTowerVisuals;

namespace
{
constexpr int kMultishotTriggerCount = 3;
constexpr int kMultishotDirectDamage = 100;
constexpr qreal kCrossbowScope = 200.0;
constexpr int kCrossbowBuildMoney = 550;
constexpr qreal kCrossbowAttackIntervalMs = 500.0;
constexpr qreal kCrossbowArrowArcHeight = 160.0;
constexpr int kCrossbowArrowFlightDurationMs = 300;
}

CrossbowHunterTower::CrossbowHunterTower(QGraphicsItem *parent)
    : BaseArrowTower(parent),
      m_hawk(nullptr),
      m_hawkTimer(nullptr),
      m_attackCount(0),
      m_usingMultishotAnimation(false)
{
    setTowerStats(TowerType::CrossbowHunter,
                  4,
                  24,
                  kCrossbowScope,
                  kCrossbowBuildMoney,
                  0,
                  kCrossbowAttackIntervalMs);

    setupArrowTowerVisual(frameOrFallback("CossbowHunter_tower.png",
                                          QSize(104, 104),
                                          QColor(82, 125, 70),
                                          "XB"));

    m_hawk = createLayer(this,
                         "CossbowHunter_hawk_0001.png",
                         QSize(80, 80),
                         QColor(70, 110, 70),
                         "H",
                         4,
                         QPointF(0.0, -20.0));

    playRepeat(this, m_hawk, m_hawkTimer, "CossbowHunter_hawk");
}

CrossbowHunterTower::~CrossbowHunterTower()
{
    stopTimer(m_hawkTimer);
}

void CrossbowHunterTower::attackMonster(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower() || !scene()) {
        return;
    }

    const bool useLeftShooter = m_nextShotFromLeft;
    m_nextShotFromLeft = !m_nextShotFromLeft;

    ++m_attackCount;

    if (m_attackCount < kMultishotTriggerCount) {
        shootCrossbowArrow(monster, useLeftShooter);
        return;
    }

    shootMultishot(monster, useLeftShooter);
    m_attackCount = 0;
}

void CrossbowHunterTower::shootCrossbowArrow(BaseMonster *monster, bool useLeftShooter)
{
    if (!monster || monster->isDead() || !scene()) {
        return;
    }

    const QPointF bulletLocalPos = useLeftShooter
                                       ? leftBulletStartLocalPos()
                                       : rightBulletStartLocalPos();

    const QPointF bulletScenePos = mapToScene(bulletLocalPos);
    const QPointF targetScenePos = monster->centerPos();

    Arrow *arrow = new Arrow();
    arrow->setMaxForce(force());
    arrow->setTarget(monster);
    arrow->setZValue(80);

    const QPointF controlPoint1(bulletScenePos.x(),
                                bulletScenePos.y() - kCrossbowArrowArcHeight);
    const QPointF controlPoint2(targetScenePos.x(),
                                targetScenePos.y() - kCrossbowArrowArcHeight);

    arrow->setBezierPath(bulletScenePos,
                         controlPoint1,
                         controlPoint2,
                         targetScenePos,
                         kCrossbowArrowFlightDurationMs);

    scene()->addItem(arrow);

    if (useLeftShooter) {
        SoundManager::playArrowShoot1();
    } else {
        SoundManager::playArrowShoot2();
    }

    onShooterAttack(useLeftShooter, monster);
    arrow->shoot();
}

void CrossbowHunterTower::shootMultishot(BaseMonster *monster, bool useLeftShooter)
{
    if (!monster || monster->isDead()) {
        return;
    }

    m_usingMultishotAnimation = true;
    onShooterAttack(useLeftShooter, monster);
    m_usingMultishotAnimation = false;

    SoundManager::playCrossbowMultishot();



    monster->takeDirectDamage(kMultishotDirectDamage);
}

QPixmap CrossbowHunterTower::createShooterPixmap() const
{
    return frameOrFallback("CossbowHunter_shooter_0001.png",
                           QSize(28, 32),
                           QColor(70, 135, 70),
                           "X");
}

QPointF CrossbowHunterTower::leftShooterLocalPos() const
{
    return QPointF(-12.0, -25.0);
}

QPointF CrossbowHunterTower::rightShooterLocalPos() const
{
    return QPointF(12.0, -25.0);
}

QPointF CrossbowHunterTower::leftBulletStartLocalPos() const
{
    return QPointF(-12.0, -30.0);
}

QPointF CrossbowHunterTower::rightBulletStartLocalPos() const
{
    return QPointF(12.0, -30.0);
}

QString CrossbowHunterTower::shootAnimationName(bool targetAbove) const
{
    if (m_usingMultishotAnimation) {
        return targetAbove ? QStringLiteral("CossbowHunter_shooter_skill_up")
                           : QStringLiteral("CossbowHunter_shooter_skill_down");
    }

    return targetAbove ? QStringLiteral("CossbowHunter_shooter_up")
                       : QStringLiteral("CossbowHunter_shooter_down");
}

QString CrossbowHunterTower::idleShooterFrameName(bool targetAbove) const
{
    return targetAbove ? QStringLiteral("CossbowHunter_shooter_0017.png")
                       : QStringLiteral("CossbowHunter_shooter_0001.png");
}
