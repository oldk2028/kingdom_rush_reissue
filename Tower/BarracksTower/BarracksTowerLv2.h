#ifndef BARRACKS_TOWER_LV2_H
#define BARRACKS_TOWER_LV2_H

#include "Tower/BarracksTower/BaseBarracksTower.h"

class BarracksTowerLv2 : public BaseBarracksTower
{
    Q_OBJECT

public:
    explicit BarracksTowerLv2(QGraphicsItem *parent = nullptr);
};

#endif
