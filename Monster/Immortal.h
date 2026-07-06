#ifndef IMMORTAL_H
#define IMMORTAL_H

#include "Monster/BaseMonster.h"

class Immortal : public BaseMonster
{
    Q_OBJECT

public:
    explicit Immortal(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

protected:
    void onDeathStarted() override;

private:
    QPixmap createImmortalPixmap() const;
};

#endif
