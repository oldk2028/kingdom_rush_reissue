#ifndef ARCHER_TOWER_LV3_H
#define ARCHER_TOWER_LV3_H

#include "Tower/ArrowTower/BaseArrowTower.h"

class ArcherTowerLv3 : public BaseArrowTower
{
    Q_OBJECT

public:
    explicit ArcherTowerLv3(QGraphicsItem *parent = nullptr);

protected:
    QPixmap createTowerPixmap() const;
};

#endif
