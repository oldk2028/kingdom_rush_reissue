#ifndef TOTEM_TOWER_H
#define TOTEM_TOWER_H

#include "Tower/ArrowTower/BaseArrowTower.h"

#include <QPointer>
#include <QTimer>

class BaseMonster;
class QGraphicsPixmapItem;

class TotemTower : public BaseArrowTower
{
public:
    explicit TotemTower(QGraphicsItem *parent = nullptr);
    ~TotemTower() override;

    void setPaused(bool paused) override;

protected:
    void attackMonster(BaseMonster *monster) override;
    QPixmap createShooterPixmap() const override;
    QPointF leftShooterLocalPos() const override;
    QPointF rightShooterLocalPos() const override;
    QPointF leftBulletStartLocalPos() const override;
    QPointF rightBulletStartLocalPos() const override;
    QString shootAnimationName(bool targetAbove) const override;
    QString idleShooterFrameName(bool targetAbove) const override;
    void onShooterAttack(bool leftShooter, BaseMonster *monster) override;

private:
    void shootTotemAxe(BaseMonster *monster, bool useLeftShooter);
    void castTotemsNear(BaseMonster *monster);
    QPointF towerSceneCenter() const;
    void restartEyesAnimation();

private:
    QGraphicsPixmapItem *m_eyesDown;
    QPointer<QTimer> m_eyesTimer;
    QTimer m_totemCooldownTimer;
    bool m_totemReady;
    bool m_totemCooldownTimerWasActiveBeforePause;
    int m_totemCooldownRemainingMs;
};

#endif
