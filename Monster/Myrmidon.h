#ifndef MYRMIDON_H
#define MYRMIDON_H

#include "Monster/BaseMonster.h"

class Myrmidon : public BaseMonster
{
public:
    explicit Myrmidon(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
