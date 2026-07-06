#include "Monster/Quetzal.h"

#include <QColor>
#include <QSize>

Quetzal::Quetzal(const QVector<QPointF> &path,
                 QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Quetzal);
    setIdleFrameName(QStringLiteral("SaurianQuetzal_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(500, 60.0, 20, 45);
    setArmor(10);
    setCanBeBlockedBySoldier(false);
    setCanBeTargetedByTower(true);
}

QPixmap Quetzal::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("SaurianQuetzal_0001.png"),
                                  QSize(68, 58),
                                  QColor(74, 145, 128));
}
