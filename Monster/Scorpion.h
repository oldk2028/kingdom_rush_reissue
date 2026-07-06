#ifndef SCORPION_H
#define SCORPION_H

#include "Monster/BaseMonster.h"


class Scorpion : public BaseMonster
{
    Q_OBJECT

public:
    explicit Scorpion(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createScorpionPixmap() const;
};

#endif
