#ifndef QUETZAL_H
#define QUETZAL_H

#include "Monster/BaseMonster.h"

class Quetzal : public BaseMonster
{
public:
    explicit Quetzal(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
