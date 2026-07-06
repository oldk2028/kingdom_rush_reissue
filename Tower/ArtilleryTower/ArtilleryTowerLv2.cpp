#include "Tower/ArtilleryTower/ArtilleryTowerLv2.h"

ArtilleryTowerLv2::ArtilleryTowerLv2(QGraphicsItem *parent)
    : BaseArtilleryTower(parent)
{
    setTowerStats(TowerType::ArtilleryLevel2,
                  2,
                  35,
                  180.0,
                  270,
                  150,
                  3000.0);

    setupArtilleryTowerVisual();
}
