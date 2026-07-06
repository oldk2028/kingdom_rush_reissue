#ifndef DESERT_ENEMY_H
#define DESERT_ENEMY_H

#include "Monster/BaseMonster.h"

class DesertEnemy : public BaseMonster
{
    Q_OBJECT

public:
    explicit DesertEnemy(int type,
                         const QVector<QPointF> &path,
                         QGraphicsItem *parent = nullptr);

private:
    QPixmap createFallbackPixmap(int type) const;
};

#endif
