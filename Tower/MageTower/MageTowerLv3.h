#ifndef MAGE_TOWER_LV3_H
#define MAGE_TOWER_LV3_H

#include "Tower/MageTower/BaseMageTower.h"

class MageTowerLv3 : public BaseMageTower
{
    Q_OBJECT

public:
    explicit MageTowerLv3(QGraphicsItem *parent = nullptr);

protected:
    QPixmap createTowerPixmap() const;
};

#endif
