#include "Monster/Priest.h"

#include "Data/GameManager.h"
#include "Sprite/EffectAnimationItem.h"

#include <QColor>
#include <QGraphicsScene>
#include <QLineF>
#include <QPointer>
#include <QSize>
#include <QtGlobal>

namespace
{
constexpr int kPriestHealAmount = 80;
constexpr int kPriestHealIntervalMs = 8000;
constexpr int kPriestFirstHealDelayMs = 3000;
constexpr qreal kPriestHealRange = 150.0;

bool isPriestHealTarget(BaseMonster *monster)
{
    if (!monster || monster->isDead()) {
        return false;
    }

    switch (monster->monsterType()) {
    case MonsterType::Canibal:
    case MonsterType::Gorilla:
    case MonsterType::Hunter:
    case MonsterType::Priest:
    case MonsterType::Shaman:
    case MonsterType::Shield:
    case MonsterType::WingRider:
    case MonsterType::CanibalOffspring:
        return true;
    default:
        return false;
    }
}

void playCenteredEffect(QGraphicsScene *scene,
                        const QString &animationName,
                        const QPointF &center,
                        qreal zValue)
{
    if (!scene || animationName.isEmpty()) {
        return;
    }

    EffectAnimationItem *effect = new EffectAnimationItem(animationName);
    if (!effect->isValid()) {
        delete effect;
        return;
    }

    effect->setPos(center);
    effect->setZValue(zValue);
    scene->addItem(effect);
    effect->start(true);
}
}

Priest::Priest(const QVector<QPointF> &path,
               QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Priest);
    setIdleFrameName(QStringLiteral("CanibalShamanPriest_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(480, 35.0, 50, 30);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);

    m_healTimer.setSingleShot(true);
    connect(&m_healTimer, &QTimer::timeout, this, [this]() {
        tryHealAlly();
        scheduleNextHeal(kPriestHealIntervalMs);
    });
    scheduleNextHeal(kPriestFirstHealDelayMs);
}

void Priest::onDeathStarted()
{
    m_healTimer.stop();
    m_healTimerWasActiveBeforePause = false;
    m_healTimerRemainingMs = 0;
}

void Priest::onPauseChanged(bool paused)
{
    if (paused) {
        m_healTimerWasActiveBeforePause = m_healTimer.isActive();
        m_healTimerRemainingMs = m_healTimerWasActiveBeforePause
                                     ? qMax(1, m_healTimer.remainingTime())
                                     : 0;
        m_healTimer.stop();
        return;
    }

    if (m_healTimerWasActiveBeforePause && !isDead()) {
        scheduleNextHeal(m_healTimerRemainingMs > 0
                             ? m_healTimerRemainingMs
                             : kPriestHealIntervalMs);
    }

    m_healTimerWasActiveBeforePause = false;
    m_healTimerRemainingMs = 0;
}

void Priest::scheduleNextHeal(int delayMs)
{
    if (isDead() || delayMs <= 0) {
        return;
    }

    if (!isPaused()) {
        m_healTimer.start(delayMs);
    }
}

void Priest::tryHealAlly()
{
    if (isDead() || isPaused() || isBlockedBySoldier()) {
        return;
    }

    BaseMonster *target = nullptr;
    int bestMissingHp = 0;
    qreal bestDistance = kPriestHealRange;

    const QVector<QPointer<BaseMonster>> monsters = GameManager::instance()->monsters();
    for (const QPointer<BaseMonster> &candidatePointer : monsters) {
        BaseMonster *candidate = candidatePointer.data();
        if (!isPriestHealTarget(candidate) || !candidate->isWounded()) {
            continue;
        }

        const qreal distance = QLineF(centerPos(), candidate->centerPos()).length();
        if (distance > kPriestHealRange) {
            continue;
        }

        const int missingHp = candidate->maxHp() - candidate->currentHp();
        if (missingHp > bestMissingHp ||
            (missingHp == bestMissingHp && distance < bestDistance)) {
            bestMissingHp = missingHp;
            bestDistance = distance;
            target = candidate;
        }
    }

    if (!target) {
        return;
    }

    const bool flipHorizontally = target->centerPos().x() < centerPos().x();
    playTemporaryMonsterAnimation(QStringLiteral("Priest_attack"), flipHorizontally, true);
    playHealEffect(target);
    target->heal(kPriestHealAmount);
}

void Priest::playHealEffect(BaseMonster *target) const
{
    if (!target || !scene()) {
        return;
    }

    const QPointF start = centerPos();
    const QPointF end = target->centerPos();
    const QPointF mid((start.x() + end.x()) / 2.0,
                      (start.y() + end.y()) / 2.0 - 12.0);

    playCenteredEffect(scene(),
                       QStringLiteral("Priest_heal_bolt"),
                       mid,
                       qMax(zValue(), target->zValue()) + 1.0);
}

QPixmap Priest::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("CanibalShamanPriest_0001.png"),
                                  QSize(46, 62),
                                  QColor(80, 150, 90));
}
