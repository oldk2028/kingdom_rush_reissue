#ifndef ARCHER_TOWER_LV2_H
#define ARCHER_TOWER_LV2_H

#include "Tower/ArrowTower/BaseArrowTower.h"

class ArcherTowerLv2 : public BaseArrowTower
{
    Q_OBJECT

public:
    explicit ArcherTowerLv2(QGraphicsItem *parent = nullptr);

protected:
    QPixmap createTowerPixmap() const;
};

#endif
