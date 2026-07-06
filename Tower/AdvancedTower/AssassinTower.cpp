#include "Tower/AdvancedTower/AssassinTower.h"

AssassinTower::AssassinTower(QGraphicsItem *parent)
    : BaseBarracksTower(parent)
{


    setTowerStats(TowerType::AssassinTower,
                  4,
                  14,
                  175.0,
                  570,
                  0,
                  0.0);

    setupBarracksTowerVisual();
}
