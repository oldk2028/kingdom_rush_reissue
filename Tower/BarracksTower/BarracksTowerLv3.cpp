#include "Tower/BarracksTower/BarracksTowerLv3.h"

BarracksTowerLv3::BarracksTowerLv3(QGraphicsItem *parent)
    : BaseBarracksTower(parent)
{
    setTowerStats(TowerType::BarracksLevel3,
                  3,
                  12,
                  170.0,
                  340,
                  230,
                  0.0);

    setupBarracksTowerVisual();
}
