#include "Scorpion.h"

#include <QColor>
#include <QSize>
#include <QString>

Scorpion::Scorpion(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Scorpion);
    setIdleFrameName(QStringLiteral("scorpion_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createScorpionPixmap());
    setMonsterStats(400, 40.0, 100, 20);
    setArmor(20);
    setCanBeBlockedBySoldier(true);
}

QPixmap Scorpion::createScorpionPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("scorpion_0001.png"),
                                  QSize(58, 38),
                                  QColor(90, 120, 40));
}
