#ifndef ARTILLERY_TOWER_LV1_H
#define ARTILLERY_TOWER_LV1_H

#include "Tower/ArtilleryTower/BaseArtilleryTower.h"

class ArtilleryTowerLv1 : public BaseArtilleryTower
{
    Q_OBJECT

public:
    explicit ArtilleryTowerLv1(QGraphicsItem *parent = nullptr);
};

#endif
