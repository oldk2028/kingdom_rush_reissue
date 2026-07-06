#include "Tower/BarracksTower/BarracksTowerLv1.h"

BarracksTowerLv1::BarracksTowerLv1(QGraphicsItem *parent)
    : BaseBarracksTower(parent)
{


    setTowerStats(TowerType::BarracksLevel1,
                  1,
                  0,
                  160.0,
                  100,
                  100,
                  0.0);

    setupBarracksTowerVisual();
}
