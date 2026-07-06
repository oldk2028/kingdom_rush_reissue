#include "Monster/Nightscale.h"

#include <QColor>
#include <QSize>

Nightscale::Nightscale(const QVector<QPointF> &path,
                 QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Nightscale);
    setIdleFrameName(QStringLiteral("SaurianNightscale_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(500, 60.0, 20, 45);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Nightscale::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("SaurianNightscale_0001.png"),
                                  QSize(50, 56),
                                  QColor(62, 120, 90));
}
