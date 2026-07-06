#include "Fallen.h"

#include <QColor>
#include <QSize>
#include <QString>

Fallen::Fallen(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Fallen);
    setIdleFrameName(QStringLiteral("fallen_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createFallenPixmap());
    setMonsterStats(100, 30.0, 30, 8);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
}

QPixmap Fallen::createFallenPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("fallen_0001.png"),
                                  QSize(44, 56),
                                  QColor(80, 110, 145));
}
