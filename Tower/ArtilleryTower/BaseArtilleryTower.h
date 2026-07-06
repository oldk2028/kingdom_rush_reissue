#ifndef BASE_ARTILLERY_TOWER_H
#define BASE_ARTILLERY_TOWER_H

#include "Tower/BaseTower.h"

#include <QPixmap>
#include <QPointF>
#include <QPointer>

class Bomb;
class QGraphicsPixmapItem;
class QTimer;

class BaseArtilleryTower : public BaseTower
{
    Q_OBJECT

public:
    explicit BaseArtilleryTower(QGraphicsItem *parent = nullptr);
    ~BaseArtilleryTower() override;

protected:
    void setupArtilleryTowerVisual();
    bool canAttackMonster(BaseMonster *monster) const override;
    void attackMonster(BaseMonster *monster) override;

    virtual Bomb *createArtilleryBomb() const;
    virtual QPointF bombStartLocalPos() const;

private:
    void createLayerItems();
    void resetAllLayersToIdle();

    QString layerFrameName(int layer, int frame = 1) const;
    QString animationName(const QString &suffix) const;

    QPixmap createLayerPixmap(int layer, int frame = 1) const;
    QPixmap createFallbackLayerPixmap(int layer) const;
    QPixmap createTransparentTowerPixmap() const;

    void applyLayerFrame(QGraphicsPixmapItem *layerItem,
                         const QPixmap &sourcePixmap);

    void playLayerAnimation(QGraphicsPixmapItem *layerItem,
                            QPointer<QTimer> &timerPointer,
                            const QString &animationName,
                            const QString &idleFrameName);

    void stopLayerAnimation(QPointer<QTimer> &timerPointer);
    void stopAllLayerAnimations();

    void fireAnimation();
    void fire(const QPointF &targetScenePos);
    void filledAnimation();

private:
    QGraphicsPixmapItem *m_towerBase;
    QGraphicsPixmapItem *m_leftShooter;
    QGraphicsPixmapItem *m_rightShooter;
    QGraphicsPixmapItem *m_barrel;
    QGraphicsPixmapItem *m_smoke;
    QGraphicsPixmapItem *m_c4;
    QGraphicsPixmapItem *m_topLayer;

    bool m_isReady;

    QPointer<QTimer> m_towerBaseAnimationTimer;
    QPointer<QTimer> m_leftShooterAnimationTimer;
    QPointer<QTimer> m_rightShooterAnimationTimer;
    QPointer<QTimer> m_barrelAnimationTimer;
    QPointer<QTimer> m_smokeAnimationTimer;
    QPointer<QTimer> m_c4AnimationTimer;
};

#endif
