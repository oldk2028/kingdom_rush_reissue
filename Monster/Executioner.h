#ifndef EXECUTIONER_H
#define EXECUTIONER_H

#include "Monster/BaseMonster.h"


class Executioner : public BaseMonster
{
    Q_OBJECT

public:
    explicit Executioner(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createExecutionerPixmap() const;
};

#endif
