#ifndef ELITE_H
#define ELITE_H

#include "Monster/BaseMonster.h"

class Elite : public BaseMonster
{
public:
    explicit Elite(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
