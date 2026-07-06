#include "Monster/Canibal.h"

#include <QColor>
#include <QSize>

Canibal::Canibal(const QVector<QPointF> &path,
             QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Canibal);
    setIdleFrameName(QStringLiteral("Canibal_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(200, 40.0, 10, 15);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Canibal::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("Canibal_0001.png"),
                                  QSize(42, 54),
                                  QColor(70, 145, 72));
}
