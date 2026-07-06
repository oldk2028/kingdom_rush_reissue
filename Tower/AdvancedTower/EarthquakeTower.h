#ifndef EARTHQUAKE_TOWER_H
#define EARTHQUAKE_TOWER_H

#include "Tower/BaseTower.h"

#include <QPointer>
#include <QTimer>

class BaseMonster;
class QGraphicsPixmapItem;
class QTimer;

class EarthquakeTower : public BaseTower
{
public:
    explicit EarthquakeTower(QGraphicsItem *parent = nullptr);
    ~EarthquakeTower() override;

    void activateImmediately() override;
    void removeTower() override;
    void setPaused(bool paused) override;

protected:
    bool canAttackMonster(BaseMonster *monster) const override;
    void attackMonster(BaseMonster *monster) override;

private:
    void shootTick();
    BaseMonster *nearestGroundMonsterInScope() const;
    bool hasAnyGroundMonster() const;
    void beginImpact(bool lavaStrike);
    void resolveImpact();
    void attackGroundMonsters(int damage);
    void playHitDecal();
    void playSmoke();
    void playLava();
    void startDrill();
    QPointF towerSceneCenter() const;

private:
    QGraphicsPixmapItem *m_operation;
    QGraphicsPixmapItem *m_glow;
    QGraphicsPixmapItem *m_hitDecal;
    QGraphicsPixmapItem *m_light;
    QPointer<QTimer> m_operationTimer;
    QPointer<QTimer> m_glowTimer;
    QPointer<QTimer> m_lightTimer;

    QTimer m_shootTimer;
    QTimer m_impactTimer;
    QTimer m_hideHitDecalTimer;
    QTimer m_hideGlowTimer;

    int m_attackCount;
    bool m_pendingLavaStrike;
};

#endif
