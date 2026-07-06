#include "Monster/Elite.h"

#include <QColor>
#include <QSize>

Elite::Elite(const QVector<QPointF> &path,
                 QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Elite);
    setIdleFrameName(QStringLiteral("SaurianElite_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(1200, 40.0, 10, 45);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Elite::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("SaurianElite_0001.png"),
                                  QSize(62, 72),
                                  QColor(105, 135, 90));
}
