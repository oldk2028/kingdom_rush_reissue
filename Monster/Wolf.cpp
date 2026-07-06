#include "Wolf.h"

#include <QColor>
#include <QSize>
#include <QString>

Wolf::Wolf(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Wolf);
    setIdleFrameName(QStringLiteral("desertWolf_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createWolfPixmap());
    setMonsterStats(35, 100.0, 20, 2);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
}

QPixmap Wolf::createWolfPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertWolf_0001.png"),
                                  QSize(46, 40),
                                  QColor(95, 95, 90));
}
