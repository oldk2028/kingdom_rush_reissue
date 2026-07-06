#ifndef RAIDER_H
#define RAIDER_H

#include "Monster/BaseMonster.h"

class Raider : public BaseMonster
{
    Q_OBJECT

public:
    explicit Raider(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createRaiderPixmap() const;
};

#endif
