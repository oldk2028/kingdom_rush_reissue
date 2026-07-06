#ifndef NIGHTSCALE_H
#define NIGHTSCALE_H

#include "Monster/BaseMonster.h"

class Nightscale : public BaseMonster
{
public:
    explicit Nightscale(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
