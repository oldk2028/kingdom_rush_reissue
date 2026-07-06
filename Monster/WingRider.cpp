#include "Monster/WingRider.h"

#include <QColor>
#include <QSize>

WingRider::WingRider(const QVector<QPointF> &path,
             QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::WingRider);
    setIdleFrameName(QStringLiteral("CanibalWingRider_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(480, 35.0, 50, 30);
    setArmor(0);
    setCanBeBlockedBySoldier(false);
    setCanBeTargetedByTower(true);
}

QPixmap WingRider::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("CanibalWingRider_0001.png"),
                                  QSize(62, 62),
                                  QColor(95, 150, 110));
}
