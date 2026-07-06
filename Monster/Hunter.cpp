#include "Monster/Hunter.h"

#include <QColor>
#include <QSize>

Hunter::Hunter(const QVector<QPointF> &path,
             QGraphicsItem *parent)
    : BaseMonster(path, parent)
{

    setMonsterType(MonsterType::Hunter);
    setIdleFrameName(QStringLiteral("CanibalHunter_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(120, 40.0, 20, 15);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
}

QPixmap Hunter::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("CanibalHunter_0001.png"),
                                  QSize(44, 56),
                                  QColor(70, 130, 68));
}
