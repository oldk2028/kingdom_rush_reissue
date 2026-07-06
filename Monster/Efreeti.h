#ifndef EFREETI_H
#define EFREETI_H

#include "Monster/BaseMonster.h"

class Efreeti : public BaseMonster
{
    Q_OBJECT

public:
    explicit Efreeti(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

private:
    QPixmap createEfreetiPixmap() const;
};

#endif
