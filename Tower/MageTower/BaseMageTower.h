#ifndef BASE_MAGE_TOWER_H
#define BASE_MAGE_TOWER_H

#include "Tower/BaseTower.h"

#include <QPixmap>
#include <QPointF>
#include <QPointer>

class QGraphicsPixmapItem;
class QTimer;

class BaseMageTower : public BaseTower
{
    Q_OBJECT

public:
    explicit BaseMageTower(QGraphicsItem *parent = nullptr);
    ~BaseMageTower() override;

protected:
    void setupMageTowerVisual(const QPixmap &towerPixmap);
    void attackMonster(BaseMonster *monster) override;

    virtual QPointF shooterLocalPos() const;
    virtual QPointF boltStartLocalPos() const;

    virtual QPixmap createShooterPixmap() const;

private:
    void updateShooterVisual();

    QString towerShineAnimationName() const;
    QString shooterAnimationName(bool targetAbove) const;
    QString towerIdleFrameName() const;
    QString shooterIdleFrameName() const;

    void playTowerAnimation(const QString &animationName);
    void playShooterAnimation(const QString &animationName);

    void applyTowerFrame(const QPixmap &sourcePixmap);
    void applyShooterFrame(const QPixmap &sourcePixmap);

    void stopTowerAnimation();
    void stopShooterAnimation();

    void resetTowerToIdle();
    void resetShooterToIdle();

protected:
    QGraphicsPixmapItem *m_shooter;

private:
    QPointer<QTimer> m_towerAnimationTimer;
    QPointer<QTimer> m_shooterAnimationTimer;
};

#endif
