#include "Monster/Immortal.h"

#include <QColor>
#include <QSize>

Immortal::Immortal(const QVector<QPointF> &path, QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Immortal);
    setIdleFrameName(QStringLiteral("desertImmortal_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createImmortalPixmap());
    setMonsterStats(290, 40.0, 100, 30);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
}

void Immortal::onDeathStarted()
{
    const QVector<QPointF> path = remainingPathFromCurrent();
    if (path.size() >= 2) {
        emit spawnRequested(static_cast<int>(MonsterType::Fallen), path, true);
    }
}

QPixmap Immortal::createImmortalPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("desertImmortal_0001.png"),
                                  QSize(76, 60),
                                  QColor(115, 96, 72));
}
