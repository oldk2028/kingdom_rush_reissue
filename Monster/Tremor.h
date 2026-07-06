#ifndef TREMOR_H
#define TREMOR_H

#include "Monster/BaseMonster.h"

class Tremor : public BaseMonster
{
    Q_OBJECT

public:
    explicit Tremor(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);

protected:
    void onStateChanged(MonsterState state) override;

private:
    QPixmap createTremorPixmap() const;
};

#endif
