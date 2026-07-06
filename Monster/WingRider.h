#ifndef WINGRIDER_H
#define WINGRIDER_H

#include "Monster/BaseMonster.h"

class WingRider : public BaseMonster
{
public:
    explicit WingRider(const QVector<QPointF> &path,
                   QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
