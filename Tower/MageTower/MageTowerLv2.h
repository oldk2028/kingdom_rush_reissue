#ifndef MAGE_TOWER_LV2_H
#define MAGE_TOWER_LV2_H

#include "Tower/MageTower/BaseMageTower.h"

class MageTowerLv2 : public BaseMageTower
{
    Q_OBJECT

public:
    explicit MageTowerLv2(QGraphicsItem *parent = nullptr);

protected:
    QPixmap createTowerPixmap() const;
};

#endif
