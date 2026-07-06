#include "Monster/Shield.h"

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
constexpr int kShieldArmorBonus = 25;
constexpr int kShieldAuraDurationMs = 5000;
constexpr int kShieldAuraIntervalMs = 9000;
constexpr int kShieldFirstAuraDelayMs = 5000;
constexpr qreal kShieldAuraRange = 160.0;

bool isShieldBuffTarget(BaseMonster *monster)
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

Shield::Shield(const QVector<QPointF> &path,
               QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    setMonsterType(MonsterType::Shield);
    setIdleFrameName(QStringLiteral("CanibalShamanShield_0001.png"));
    setHealthBarColor(QColor(65, 205, 95));
    setMonsterPixmap(createMonsterPixmap());
    setMonsterStats(480, 35.0, 50, 30);
    setArmor(0);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);

    m_auraTimer.setSingleShot(true);
    connect(&m_auraTimer, &QTimer::timeout, this, [this]() {
        tryCastArmorAura();
        scheduleNextAura(kShieldAuraIntervalMs);
    });
    scheduleNextAura(kShieldFirstAuraDelayMs);
}

void Shield::onDeathStarted()
{
    m_auraTimer.stop();
    m_auraTimerWasActiveBeforePause = false;
    m_auraTimerRemainingMs = 0;
}

void Shield::onPauseChanged(bool paused)
{
    if (paused) {
        m_auraTimerWasActiveBeforePause = m_auraTimer.isActive();
        m_auraTimerRemainingMs = m_auraTimerWasActiveBeforePause
                                     ? qMax(1, m_auraTimer.remainingTime())
                                     : 0;
        m_auraTimer.stop();
        return;
    }

    if (m_auraTimerWasActiveBeforePause && !isDead()) {
        scheduleNextAura(m_auraTimerRemainingMs > 0
                             ? m_auraTimerRemainingMs
                             : kShieldAuraIntervalMs);
    }

    m_auraTimerWasActiveBeforePause = false;
    m_auraTimerRemainingMs = 0;
}

void Shield::scheduleNextAura(int delayMs)
{
    if (isDead() || delayMs <= 0) {
        return;
    }

    if (!isPaused()) {
        m_auraTimer.start(delayMs);
    }
}

void Shield::tryCastArmorAura()
{
    if (isDead() || isPaused() || isBlockedBySoldier()) {
        return;
    }

    bool affectedAny = false;
    const QVector<QPointer<BaseMonster>> monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &candidatePointer : monsters) {
        BaseMonster *candidate = candidatePointer.data();
        if (!isShieldBuffTarget(candidate)) {
            continue;
        }

        if (QLineF(centerPos(), candidate->centerPos()).length() <= kShieldAuraRange) {
            candidate->applyTemporaryArmorBonus(kShieldArmorBonus, kShieldAuraDurationMs);
            playArmorEffect(candidate);
            affectedAny = true;
        }
    }

    if (affectedAny) {
        playTemporaryMonsterAnimation(QStringLiteral("Shield_attack"), false, true);
    }
}

void Shield::playArmorEffect(BaseMonster *target) const
{
    if (!target || !scene()) {
        return;
    }

    playCenteredEffect(scene(),
                       QStringLiteral("Shaman_magic_buff"),
                       target->centerPos() + QPointF(0.0, -8.0),
                       target->zValue() + 1.0);
}

QPixmap Shield::createMonsterPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("CanibalShamanShield_0001.png"),
                                  QSize(50, 64),
                                  QColor(80, 130, 80));
}
