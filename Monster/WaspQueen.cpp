#include "Monster/WaspQueen.h"

#include <QColor>
#include <QSize>

WaspQueen::WaspQueen(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::WaspQueen);
    setIdleFrameName(QStringLiteral("wasp_queen_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createWaspQueenPixmap());
    setMonsterStats(320, 30.0, 50, 0);
    setArmor(10);
    setCanBeBlockedBySoldier(false);
}

QPixmap WaspQueen::createWaspQueenPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("wasp_queen_0001.png"),
                                  QSize(76, 112),
                                  QColor(210, 170, 65));
}
