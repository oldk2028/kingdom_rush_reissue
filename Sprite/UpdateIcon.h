#ifndef UPDATE_ICON_H
#define UPDATE_ICON_H

#include "Sprite/TowerIcon/BaseBuildIcon.h"

class UpdateIcon : public BaseBuildIcon
{
    Q_OBJECT

public:
    explicit UpdateIcon(int money, QGraphicsItem *parent = nullptr);
};

#endif
