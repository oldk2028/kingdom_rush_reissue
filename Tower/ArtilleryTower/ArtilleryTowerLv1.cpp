#include "Tower/ArtilleryTower/ArtilleryTowerLv1.h"

ArtilleryTowerLv1::ArtilleryTowerLv1(QGraphicsItem *parent)
    : BaseArtilleryTower(parent)
{
    setTowerStats(TowerType::ArtilleryLevel1,
                  1,
                  20,
                  160.0,
                  120,
                  150,
                  3000.0);

    setupArtilleryTowerVisual();
}
