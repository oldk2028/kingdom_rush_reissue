#ifndef BASE_ARROW_TOWER_H
#define BASE_ARROW_TOWER_H

#include "Tower/BaseTower.h"

#include <QPixmap>
#include <QPointF>
#include <QPointer>

class QGraphicsPixmapItem;
class QTimer;

class BaseArrowTower : public BaseTower
{
    Q_OBJECT

public:
    explicit BaseArrowTower(QGraphicsItem *parent = nullptr);
    ~BaseArrowTower() override;

protected:
    void setupArrowTowerVisual(const QPixmap &towerPixmap);
    void attackMonster(BaseMonster *monster) override;

    virtual QPointF leftShooterLocalPos() const;
    virtual QPointF rightShooterLocalPos() const;

    virtual QPointF leftBulletStartLocalPos() const;
    virtual QPointF rightBulletStartLocalPos() const;

    virtual QPixmap createShooterPixmap() const;
    virtual void onShooterAttack(bool leftShooter, BaseMonster *monster);

private:
    void updateShooterVisuals();

    virtual QString shootAnimationName(bool targetAbove) const;
    virtual QString idleShooterFrameName(bool targetAbove) const;

    void playShooterAnimation(QGraphicsPixmapItem *shooter,
                              bool leftShooter,
                              const QString &animationName,
                              bool targetOnLeft,
                              bool targetAbove);

    void applyShooterFrame(QGraphicsPixmapItem *shooter,
                           const QPixmap &sourcePixmap,
                           bool flipped);

    void stopShooterAnimation(bool leftShooter);
    void resetShooterToIdle(QGraphicsPixmapItem *shooter,
                            bool targetOnLeft,
                            bool targetAbove);

protected:
    QGraphicsPixmapItem *m_leftShooter;
    QGraphicsPixmapItem *m_rightShooter;
    bool m_nextShotFromLeft;

private:
    QPointer<QTimer> m_leftShooterAnimationTimer;
    QPointer<QTimer> m_rightShooterAnimationTimer;
};

#endif
