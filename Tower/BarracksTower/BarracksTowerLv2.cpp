#include "Tower/BarracksTower/BarracksTowerLv2.h"

BarracksTowerLv2::BarracksTowerLv2(QGraphicsItem *parent)
    : BaseBarracksTower(parent)
{
    setTowerStats(TowerType::BarracksLevel2,
                  2,
                  8,
                  150.0,
                  180,
                  160,
                  0.0);

    setupBarracksTowerVisual();
}
