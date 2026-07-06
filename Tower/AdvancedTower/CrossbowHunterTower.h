#ifndef CROSSBOW_HUNTER_TOWER_H
#define CROSSBOW_HUNTER_TOWER_H

#include "Tower/ArrowTower/BaseArrowTower.h"

#include <QPointer>

class BaseMonster;
class QGraphicsPixmapItem;
class QTimer;

class CrossbowHunterTower : public BaseArrowTower
{
public:
    explicit CrossbowHunterTower(QGraphicsItem *parent = nullptr);
    ~CrossbowHunterTower() override;

protected:
    void attackMonster(BaseMonster *monster) override;
    QPixmap createShooterPixmap() const override;
    QPointF leftShooterLocalPos() const override;
    QPointF rightShooterLocalPos() const override;
    QPointF leftBulletStartLocalPos() const override;
    QPointF rightBulletStartLocalPos() const override;
    QString shootAnimationName(bool targetAbove) const override;
    QString idleShooterFrameName(bool targetAbove) const override;

private:
    void shootCrossbowArrow(BaseMonster *monster, bool useLeftShooter);
    void shootMultishot(BaseMonster *monster, bool useLeftShooter);

private:
    QGraphicsPixmapItem *m_hawk;
    QPointer<QTimer> m_hawkTimer;
    int m_attackCount;
    bool m_usingMultishotAnimation;
};

#endif
