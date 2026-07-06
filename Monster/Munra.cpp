#include "Monster/Munra.h"

#include <QColor>
#include <QSize>

Munra::Munra(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Munra);
    setIdleFrameName(QStringLiteral("desertMunra_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createMunraPixmap());
    setMonsterStats(800, 20.0, 150, 10);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
}

QPixmap Munra::createMunraPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertMunra_0001.png"),
                                  QSize(74, 52),
                                  QColor(92, 70, 132));
}
