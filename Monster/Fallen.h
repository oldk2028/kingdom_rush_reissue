#ifndef FALLEN_H
#define FALLEN_H

#include "Monster/BaseMonster.h"


class Fallen : public BaseMonster
{
    Q_OBJECT

public:
    explicit Fallen(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createFallenPixmap() const;
};

#endif
