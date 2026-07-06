#include "Sprite/TowerIcon/SellIcon.h"

SellIcon::SellIcon(QGraphicsItem *parent)
    : BaseBuildIcon(BaseBuildIcon::Sell, 0, parent)
{
    setPriceVisible(false);
    refreshByGold(0);
}
