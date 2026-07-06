#ifndef NECROMANCER_TOWER_H
#define NECROMANCER_TOWER_H

#include "Tower/BaseTower.h"

#include <QPointer>
#include <QTimer>

class BaseMonster;
class DeathKnight;
class QGraphicsPixmapItem;
class QTimer;

class NecromancerTower : public BaseTower
{
public:
    explicit NecromancerTower(QGraphicsItem *parent = nullptr);
    ~NecromancerTower() override;

    void activateImmediately() override;
    void removeTower() override;
    void setPaused(bool paused) override;
    void setRallyPoint(const QPointF &scenePoint);

protected:
    void attackMonster(BaseMonster *monster) override;

private:
    void createDeathKnight(const QPointF &localPoint);
    void removeDeathKnight();
    void cureDeathKnight();
    void showGlowBriefly();

private:
    QGraphicsPixmapItem *m_shooter;
    QGraphicsPixmapItem *m_glow;
    QGraphicsPixmapItem *m_effect;
    QPointer<QTimer> m_shooterTimer;
    QPointer<QTimer> m_effectTimer;
    QPointer<DeathKnight> m_deathKnight;
    QPointF m_deathKnightRallyPoint;
    QTimer m_cureTimer;
    bool m_cureTimerWasActiveBeforePause;
};

#endif
