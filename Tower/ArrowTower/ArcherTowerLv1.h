#ifndef ARCHER_TOWER_LV1_H
#define ARCHER_TOWER_LV1_H

#include "Tower/ArrowTower/BaseArrowTower.h"

class ArcherTowerLv1 : public BaseArrowTower
{
    Q_OBJECT

public:
    explicit ArcherTowerLv1(QGraphicsItem *parent = nullptr);

protected:
    QPixmap createTowerPixmap() const;
};

#endif
