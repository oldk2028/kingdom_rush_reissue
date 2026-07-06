#include "Monster/Gorilla.h"

#include <QColor>
#include <QSize>

Gorilla::Gorilla(const QVector<QPointF> &path,
             QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Gorilla);
    setIdleFrameName(QStringLiteral("Gorilla_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(2500, 30.0, 500, 60);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Gorilla::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("Gorilla_0001.png"),
                                  QSize(82, 90),
                                  QColor(105, 80, 58));
}
