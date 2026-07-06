#ifndef HUNTER_H
#define HUNTER_H

#include "Monster/BaseMonster.h"

class Hunter : public BaseMonster
{
public:
    explicit Hunter(const QVector<QPointF> &path,
                   QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap() const;
};

#endif
