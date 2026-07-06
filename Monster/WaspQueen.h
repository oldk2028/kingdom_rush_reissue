#ifndef WASP_QUEEN_H
#define WASP_QUEEN_H

#include "Monster/BaseMonster.h"

class WaspQueen : public BaseMonster
{
    Q_OBJECT

public:
    explicit WaspQueen(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createWaspQueenPixmap() const;
};

#endif
