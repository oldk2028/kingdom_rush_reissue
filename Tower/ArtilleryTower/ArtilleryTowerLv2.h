#ifndef ARTILLERY_TOWER_LV2_H
#define ARTILLERY_TOWER_LV2_H

#include "Tower/ArtilleryTower/BaseArtilleryTower.h"

class ArtilleryTowerLv2 : public BaseArtilleryTower
{
    Q_OBJECT

public:
    explicit ArtilleryTowerLv2(QGraphicsItem *parent = nullptr);
};

#endif
