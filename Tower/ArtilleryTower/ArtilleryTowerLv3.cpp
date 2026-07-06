#include "Tower/ArtilleryTower/ArtilleryTowerLv3.h"

ArtilleryTowerLv3::ArtilleryTowerLv3(QGraphicsItem *parent)
    : BaseArtilleryTower(parent)
{
    setTowerStats(TowerType::ArtilleryLevel3,
                  3,
                  55,
                  200.0,
                  320,
                  230,
                  3000.0);

    setupArtilleryTowerVisual();
}
