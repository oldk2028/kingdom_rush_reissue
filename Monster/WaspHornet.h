#ifndef WASPHORNET_H
#define WASPHORNET_H

#include "Monster/BaseMonster.h"


class WaspHornet : public BaseMonster
{
    Q_OBJECT

public:
    explicit WaspHornet(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createWaspHornetPixmap() const;
};

#endif
