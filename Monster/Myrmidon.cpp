#include "Monster/Myrmidon.h"

#include <QColor>
#include <QSize>

Myrmidon::Myrmidon(const QVector<QPointF> &path,
                 QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Myrmidon);
    setIdleFrameName(QStringLiteral("SaurianMyrmidon_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(1200, 40.0, 10, 45);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Myrmidon::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("SaurianMyrmidon_0001.png"),
                                  QSize(62, 72),
                                  QColor(94, 142, 92));
}
