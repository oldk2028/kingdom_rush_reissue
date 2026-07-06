#include "Thug.h"

#include <QColor>
#include <QSize>
#include <QString>

Thug::Thug(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Thug);
    setIdleFrameName(QStringLiteral("desertThug_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createThugPixmap());
    setMonsterStats(35, 40.0, 10, 8);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
}

QPixmap Thug::createThugPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertThug_0001.png"),
                                  QSize(38, 48),
                                  QColor(146, 93, 55));
}
