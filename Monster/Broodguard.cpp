#include "Monster/Broodguard.h"

#include <QColor>
#include <QSize>

Broodguard::Broodguard(const QVector<QPointF> &path,
                 QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Broodguard);
    setIdleFrameName(QStringLiteral("SaurianBroodguard_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(400, 40.0, 10, 15);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Broodguard::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("SaurianBroodguard_0001.png"),
                                  QSize(54, 62),
                                  QColor(88, 145, 82));
}
