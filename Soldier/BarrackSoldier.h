#ifndef BARRACK_SOLDIER_H
#define BARRACK_SOLDIER_H

#include "Soldier/BaseSoldier.h"

#include <QPixmap>

class BarrackSoldier : public BaseSoldier
{
    Q_OBJECT

public:
    explicit BarrackSoldier(int level, QGraphicsItem *parent = nullptr);

protected:
    QString idleFrameName() const override;
    QString runAnimationName() const override;
    QString attackAnimationName() const override;
    QString deathAnimationName() const override;
    int attackIntervalMs() const override;
    AttackProfile nextAttackProfile() override;

private:
    QPixmap createSoldierPixmap() const;

private:
    int m_attackCount;
};

#endif
