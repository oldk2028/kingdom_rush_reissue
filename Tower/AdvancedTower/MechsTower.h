#ifndef MECHS_TOWER_H
#define MECHS_TOWER_H

#include "Tower/BaseTower.h"

#include <QPointer>

class Mecha;
class QGraphicsPixmapItem;
class QTimer;
class QVariantAnimation;

class MechsTower : public BaseTower
{
public:
    explicit MechsTower(QGraphicsItem *parent = nullptr);
    ~MechsTower() override;

    void activateImmediately() override;
    void removeTower() override;
    void setPaused(bool paused) override;
    void setRallyPoint(const QPointF &scenePoint);

protected:
    bool canAttackMonster(BaseMonster *monster) const override;
    void attackMonster(BaseMonster *monster) override;

private:
    void playBuildAnimation();
    void resetLayersToIdle();
    void createMecha();
    void removeMecha();
    QPointF towerSceneCenter() const;

private:
    QGraphicsPixmapItem *m_layer3;
    QGraphicsPixmapItem *m_layer4;
    QGraphicsPixmapItem *m_layer6;
    QGraphicsPixmapItem *m_layer7;
    QGraphicsPixmapItem *m_layer8;
    QGraphicsPixmapItem *m_layer9;
    QPointer<QTimer> m_layer3Timer;
    QPointer<QTimer> m_layer4Timer;
    QPointer<QTimer> m_layer6Timer;
    QPointer<QTimer> m_layer7Timer;
    QPointer<QTimer> m_layer8Timer;
    QPointer<QTimer> m_layer9Timer;
    QPointer<QVariantAnimation> m_revealAnimation;
    QPointer<Mecha> m_mecha;
    QPointF m_mechaRallyPoint;
};

#endif
