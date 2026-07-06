#ifndef BROODGUARD_H
#define BROODGUARD_H

#include "Monster/BaseMonster.h"

class Broodguard : public BaseMonster
{
public:
    explicit Broodguard(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
