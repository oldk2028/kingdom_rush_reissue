#ifndef THUG_H
#define THUG_H

#include "Monster/BaseMonster.h"


class Thug : public BaseMonster
{
    Q_OBJECT

public:
    explicit Thug(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createThugPixmap() const;
};

#endif
