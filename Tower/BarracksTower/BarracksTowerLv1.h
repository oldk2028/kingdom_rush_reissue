#ifndef BARRACKS_TOWER_LV1_H
#define BARRACKS_TOWER_LV1_H

#include "Tower/BarracksTower/BaseBarracksTower.h"

class BarracksTowerLv1 : public BaseBarracksTower
{
    Q_OBJECT

public:
    explicit BarracksTowerLv1(QGraphicsItem *parent = nullptr);
};

#endif
