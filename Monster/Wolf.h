#ifndef WOLF_H
#define WOLF_H

#include "Monster/BaseMonster.h"


class Wolf : public BaseMonster
{
    Q_OBJECT

public:
    explicit Wolf(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createWolfPixmap() const;
};

#endif
