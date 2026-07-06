#ifndef CANIBAL_OFFSPRING_H
#define CANIBAL_OFFSPRING_H

#include "Monster/BaseMonster.h"

class CanibalOffspring : public BaseMonster
{
    Q_OBJECT

public:
    explicit CanibalOffspring(const QVector<QPointF> &path,
                              QGraphicsItem *parent = nullptr);

private:
    QPixmap createCanibalOffspringPixmap() const;
};

#endif
