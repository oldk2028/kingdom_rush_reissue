#include "Monster/Raider.h"

#include <QColor>
#include <QSize>

Raider::Raider(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Raider);
    setIdleFrameName(QStringLiteral("desertRaider_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createRaiderPixmap());
    setMonsterStats(160, 40.0, 30, 8);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
}

QPixmap Raider::createRaiderPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertRaider_0001.png"),
                                  QSize(64, 48),
                                  QColor(120, 95, 65));
}
