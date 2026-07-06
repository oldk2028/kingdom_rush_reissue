#ifndef BLAZEFANG_H
#define BLAZEFANG_H

#include "Monster/BaseMonster.h"

class Blazefang : public BaseMonster
{
public:
    explicit Blazefang(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
