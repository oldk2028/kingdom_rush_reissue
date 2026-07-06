#ifndef CANIBAL_H
#define CANIBAL_H

#include "Monster/BaseMonster.h"

class Canibal : public BaseMonster
{
public:
    explicit Canibal(const QVector<QPointF> &path,
                   QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
