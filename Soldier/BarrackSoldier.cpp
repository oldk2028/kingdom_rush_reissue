#include "Soldier/BarrackSoldier.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>
#include <QtGlobal>

BarrackSoldier::BarrackSoldier(int level, QGraphicsItem *parent)
    : BaseSoldier(parent),
      m_attackCount(level == 5 ? 1 : 0)
{
    switch (level) {
    case 1:
        setSoldierStats(1, 3, 50);
        break;
    case 2:
        setSoldierStats(2, 8, 80);
        break;
    case 3:
        setSoldierStats(3, 12, 120);
        break;
    case 4:
        setSoldierStats(4, 14, 150);
        break;
    case 5:
        setSoldierStats(5, 20, 200);
        break;
    default:
        setSoldierStats(qMax(1, level), 3 * qMax(1, level), 50);
        break;
    }

    setupSoldierVisual(createSoldierPixmap());
}

QString BarrackSoldier::idleFrameName() const
{
    if (level() == 4) {
        return QStringLiteral("Soldier_Assassin_0001.png");
    }

    if (level() == 5) {
        return QStringLiteral("Templar_0001.png");
    }

    return BaseSoldier::idleFrameName();
}

QString BarrackSoldier::runAnimationName() const
{
    if (level() == 4) {
        return QStringLiteral("Assassin_run");
    }

    if (level() == 5) {
        return QStringLiteral("Templar_run");
    }

    return BaseSoldier::runAnimationName();
}

QString BarrackSoldier::attackAnimationName() const
{
    if (level() == 4) {
        return QStringLiteral("Assassin_attack");
    }

    if (level() == 5) {
        return QStringLiteral("Templar_attack");
    }

    return BaseSoldier::attackAnimationName();
}

QString BarrackSoldier::deathAnimationName() const
{
    if (level() == 4) {
        return QStringLiteral("Assassin_dead");
    }

    if (level() == 5) {
        return QStringLiteral("Templar_dead");
    }

    return BaseSoldier::deathAnimationName();
}

int BarrackSoldier::attackIntervalMs() const
{
    return level() == 5 ? 1500 : 1000;
}

BaseSoldier::AttackProfile BarrackSoldier::nextAttackProfile()
{
    if (level() == 4) {
        AttackProfile profile;
        profile.directDamage = true;
        profile.goldReward = 5;

        if (m_attackCount == 0) {
            profile.damage = force();
            profile.animationName = QStringLiteral("Assassin_attack");
        } else if (m_attackCount == 1) {

            profile.damage = force();
            profile.takeCounterDamage = false;
            profile.animationName = QStringLiteral("Assassin_skill2");
        } else {

            profile.damage = force() + 30;
            profile.animationName = QStringLiteral("Assassin_skill1");
        }

        m_attackCount = (m_attackCount + 1) % 3;
        return profile;
    }

    if (level() == 5) {
        AttackProfile profile;
        profile.directDamage = true;
        profile.goldReward = 5;

        const int phase = 5 % m_attackCount;

        if (phase == 0) {

            profile.damage = force() + 30;
            profile.animationName = QStringLiteral("Templar_skill1");
        } else if (phase == 1) {
            profile.damage = force();
            profile.animationName = QStringLiteral("Templar_attack");
        } else {

            profile.takeCounterDamage = false;
            profile.healToFull = true;
            profile.animationName = QStringLiteral("Templar_skill2");
        }

        ++m_attackCount;
        if (m_attackCount == 6) {
            m_attackCount = 1;
        }

        return profile;
    }

    return BaseSoldier::nextAttackProfile();
}

QPixmap BarrackSoldier::createSoldierPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    const QString frameName = idleFrameName();

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(30, 42);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(92, 122, 72)));
    painter.setPen(QPen(QColor(42, 61, 36), 2));
    painter.drawRoundedRect(QRectF(8, 18, 14, 18), 4, 4);

    painter.setBrush(QBrush(QColor(224, 184, 128)));
    painter.drawEllipse(QRectF(8, 6, 14, 14));

    painter.setPen(QPen(QColor(88, 74, 52), 3));
    painter.drawLine(QPointF(23, 18), QPointF(28, 10));

    painter.setPen(QPen(QColor(45, 35, 25), 2));
    painter.drawLine(QPointF(11, 35), QPointF(8, 41));
    painter.drawLine(QPointF(19, 35), QPointF(22, 41));

    return pixmap;
}
