#include "Monster/Efreeti.h"

#include <QColor>
#include <QSize>

Efreeti::Efreeti(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Efreeti);
    setIdleFrameName(QStringLiteral("desertEfreeti_0001.png"));
    setHealthBarColor(QColor(220, 90, 50));
    setMonsterPixmap(createEfreetiPixmap());
    setMonsterStats(100, 50.0, 20, 15);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Efreeti::createEfreetiPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertEfreeti_0001.png"),
                                  QSize(92, 88),
                                  QColor(210, 90, 50));
}
