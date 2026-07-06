#ifndef GORILLA_H
#define GORILLA_H

#include "Monster/BaseMonster.h"

class Gorilla : public BaseMonster
{
public:
    explicit Gorilla(const QVector<QPointF> &path,
                   QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
