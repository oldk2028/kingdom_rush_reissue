#include "Monster/CanibalOffspring.h"

#include <QColor>
#include <QSize>

CanibalOffspring::CanibalOffspring(const QVector<QPointF> &path,
                                   QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::CanibalOffspring);
    setIdleFrameName(QStringLiteral("CanibalBoos_Offspring_0001.png"));
    setHealthBarColor(QColor(210, 120, 60));
    setMonsterPixmap(createCanibalOffspringPixmap());

    setMonsterStats(100, 50.0, 20, 15);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap CanibalOffspring::createCanibalOffspringPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("CanibalBoos_Offspring_0001.png"),
                                  QSize(82, 82),
                                  QColor(210, 120, 60));
}
