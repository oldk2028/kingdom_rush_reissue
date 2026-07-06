#ifndef MAGE_TOWER_LV1_H
#define MAGE_TOWER_LV1_H

#include "Tower/MageTower/BaseMageTower.h"

class MageTowerLv1 : public BaseMageTower
{
    Q_OBJECT

public:
    explicit MageTowerLv1(QGraphicsItem *parent = nullptr);

private:
    QPixmap createTowerPixmap() const;
};

#endif
