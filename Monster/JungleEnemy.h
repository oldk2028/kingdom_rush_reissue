#ifndef JUNGLE_ENEMY_H
#define JUNGLE_ENEMY_H

#include "Monster/BaseMonster.h"

class JungleEnemy : public BaseMonster
{
public:
    explicit JungleEnemy(int type,
                         const QVector<QPointF> &path,
                         QGraphicsItem *parent = nullptr);

private:
    QPixmap createMonsterPixmap(int type) const;
};

#endif
