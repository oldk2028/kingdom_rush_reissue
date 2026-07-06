#ifndef MUNRA_H
#define MUNRA_H

#include "Monster/BaseMonster.h"

class Munra : public BaseMonster
{
    Q_OBJECT

public:
    explicit Munra(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createMunraPixmap() const;
};

#endif
