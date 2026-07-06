#include "Executioner.h"

#include <QColor>
#include <QSize>
#include <QString>

Executioner::Executioner(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Executioner);
    setIdleFrameName(QStringLiteral("desertExecutioner_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createExecutionerPixmap());
    setMonsterStats(4000, 15.0, 800, 8);
    setArmor(20);
    setCanBeBlockedBySoldier(true);
}

QPixmap Executioner::createExecutionerPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertExecutioner_0001.png"),
                                  QSize(62, 78),
                                  QColor(120, 55, 45));
}
