#include "WaspHornet.h"

#include <QColor>
#include <QSize>
#include <QString>

WaspHornet::WaspHornet(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::WaspHornet);
    setIdleFrameName(QStringLiteral("wasp_hornet_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createWaspHornetPixmap());
    setMonsterStats(70, 50.0, 30, 0);
    setArmor(10);
    setCanBeBlockedBySoldier(false);
}

QPixmap WaspHornet::createWaspHornetPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("wasp_hornet_0001.png"),
                                  QSize(46, 42),
                                  QColor(185, 150, 55));
}
