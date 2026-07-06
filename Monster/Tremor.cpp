#include "Monster/Tremor.h"

#include <QColor>
#include <QSize>

Tremor::Tremor(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Tremor);
    setIdleFrameName(QStringLiteral("tremor_0001.png"));
    setHealthBarColor(QColor(40, 210, 70));
    setMonsterPixmap(createTremorPixmap());
    setMonsterStats(35, 50.0, 10, 8);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(false);
    setHealthBarVisible(false);
}

void Tremor::onStateChanged(MonsterState state)
{
    const bool surfaced = state == MonsterState::AttackLeft ||
                          state == MonsterState::AttackRight;
    setCanBeTargetedByTower(surfaced);
    setHealthBarVisible(surfaced);
    BaseMonster::onStateChanged(state);
}

QPixmap Tremor::createTremorPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("tremor_0001.png"),
                                  QSize(68, 64),
                                  QColor(88, 72, 55));
}
