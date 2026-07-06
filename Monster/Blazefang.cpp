#include "Monster/Blazefang.h"

#include <QColor>
#include <QSize>

Blazefang::Blazefang(const QVector<QPointF> &path,
                 QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Blazefang);
    setIdleFrameName(QStringLiteral("SaurianBlazefang_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(200, 40.0, 10, 15);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Blazefang::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("SaurianBlazefang_0001.png"),
                                  QSize(46, 58),
                                  QColor(85, 150, 72));
}
