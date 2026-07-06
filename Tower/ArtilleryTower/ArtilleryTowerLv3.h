#ifndef ARTILLERY_TOWER_LV3_H
#define ARTILLERY_TOWER_LV3_H

#include "Tower/ArtilleryTower/BaseArtilleryTower.h"

class ArtilleryTowerLv3 : public BaseArtilleryTower
{
    Q_OBJECT

public:
    explicit ArtilleryTowerLv3(QGraphicsItem *parent = nullptr);
};

#endif
