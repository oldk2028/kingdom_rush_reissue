#ifndef ARCH_MAGE_TOWER_H
#define ARCH_MAGE_TOWER_H

#include "Tower/BaseTower.h"

#include <QPointer>
#include <QTimer>
#include <array>

class ArchMageBolt;
class BaseMonster;
class QGraphicsPixmapItem;
class QTimer;

class ArchMageTower : public BaseTower
{
public:
    explicit ArchMageTower(QGraphicsItem *parent = nullptr);
    ~ArchMageTower() override;

    void activateImmediately() override;
    void removeTower() override;
    void setPaused(bool paused) override;

protected:
    void attackMonster(BaseMonster *monster) override;

private:
    void buildDelayBolt();
    void shootDelayBoltsAt(BaseMonster *monster, const QPointF &targetScenePos);
    void castTwisterAt(BaseMonster *monster);
    void clearDelayBolts();

    void startSkillTimers();
    void stopSkillTimers();

    QPointF boltStartScenePos() const;
    QPointF chargeStartScenePos() const;
    QPointF chargeTargetScenePos(int index) const;

private:
    QGraphicsPixmapItem *m_shooter;
    QPointer<QTimer> m_shooterTimer;

    std::array<QPointer<ArchMageBolt>, 3> m_delayBolts;
    QTimer m_prechargeTimer;
    QTimer m_twisterTimer;
};

#endif
