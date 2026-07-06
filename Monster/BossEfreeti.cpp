#include "Monster/BossEfreeti.h"

#include "Data/AnimationManager.h"
#include "Data/SoundManager.h"

#include <QColor>
#include <QGraphicsPixmapItem>
#include <QSize>

namespace
{
constexpr int kFirstSkillDelayMs = 5000;
constexpr int kSkillIntervalMs = 20000;
constexpr int kSkillSummonDelayMs = 3700;
constexpr int kSkillCastCount = 3;
constexpr int kEfreetiStartIndexOffset = 10;
}

BossEfreeti::BossEfreeti(const QVector<QPointF> &path,
                         const QVector<QVector<QVector<QPointF>>> &sonPaths,
                         QGraphicsItem *parent)
    : BaseMonster(path, parent),
      m_sonPaths(sonPaths),
      m_cloudItem(nullptr),
      m_cloudFrameIndex(0),
      m_skillCastsRemaining(kSkillCastCount),
      m_deathSoundPlayed(false),
      m_skillTimerWasActiveBeforePause(false),
      m_summonTimerWasActiveBeforePause(false),
      m_cloudTimerWasActiveBeforePause(false)
{
    setMonsterType(MonsterType::BossEfreeti);
    setIdleFrameName(QStringLiteral("Boss_Efreeti_0001.png"));
    setHealthBarColor(QColor(220, 80, 45));
    setMonsterPixmap(createBossEfreetiPixmap());
    setMonsterStats(5550, 20.0, 1500, 50);
    setArmor(10);
    setCanBeBlockedBySoldier(true);

    setupCloud();

    m_skillTimer.setSingleShot(true);
    m_summonTimer.setSingleShot(true);
    connect(&m_skillTimer, &QTimer::timeout,
            this, &BossEfreeti::beginSkill);
    connect(&m_summonTimer, &QTimer::timeout,
            this, &BossEfreeti::summonEfreeti);

    m_skillTimer.start(kFirstSkillDelayMs);
    SoundManager::playBossEfreetiEvilLaugh();
}

void BossEfreeti::onDeathStarted()
{
    m_skillTimer.stop();
    m_summonTimer.stop();
    m_cloudTimer.stop();

    if (m_cloudItem) {
        m_cloudItem->setVisible(false);
    }
}

void BossEfreeti::onStateChanged(MonsterState state)
{
    if ((state == MonsterState::AttackLeft || state == MonsterState::AttackRight)) {
        SoundManager::playBossEfreetiClapping();
    } else if (state == MonsterState::Death && !m_deathSoundPlayed) {
        m_deathSoundPlayed = true;
        SoundManager::playBossEfreetiDeath();
    }

    BaseMonster::onStateChanged(state);
}

void BossEfreeti::onPauseChanged(bool paused)
{
    if (paused) {
        m_skillTimerWasActiveBeforePause = m_skillTimer.isActive();
        m_summonTimerWasActiveBeforePause = m_summonTimer.isActive();
        m_cloudTimerWasActiveBeforePause = m_cloudTimer.isActive();

        m_skillTimer.stop();
        m_summonTimer.stop();
        m_cloudTimer.stop();
        return;
    }

    if (m_cloudTimerWasActiveBeforePause && !m_cloudFrames.isEmpty()) {
        m_cloudTimer.start();
    }

    if (m_summonTimerWasActiveBeforePause && !isDead()) {
        m_summonTimer.start(qMin(1000, kSkillSummonDelayMs));
    }

    if (m_skillTimerWasActiveBeforePause && m_skillCastsRemaining > 0 && !isDead()) {
        m_skillTimer.start(kSkillIntervalMs);
    }
}

void BossEfreeti::advanceCloudAnimation()
{
    if (m_cloudFrames.isEmpty() || !m_cloudItem) {
        m_cloudTimer.stop();
        return;
    }

    m_cloudFrameIndex = (m_cloudFrameIndex + 1) % m_cloudFrames.size();
    const QPixmap pixmap = m_cloudFrames.at(m_cloudFrameIndex);
    m_cloudItem->setPixmap(pixmap);
    m_cloudItem->setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
}

void BossEfreeti::beginSkill()
{
    if (isDead() || m_skillCastsRemaining <= 0) {
        return;
    }

    --m_skillCastsRemaining;

    SoundManager::playBossEfreetiClapping();
    playTemporaryMonsterAnimation(QStringLiteral("Boss_Efreeti_skill"), false, true);
    m_summonTimer.start(kSkillSummonDelayMs);

    if (m_skillCastsRemaining > 0) {
        m_skillTimer.start(kSkillIntervalMs);
    }
}

void BossEfreeti::summonEfreeti()
{
    if (isDead()) {
        return;
    }

    const int startIndex = currentTargetPathIndex() + kEfreetiStartIndexOffset;
    bool spawned = false;

    for (const QVector<QVector<QPointF>> &roadPaths : m_sonPaths) {
        for (int pathIndex = 1; pathIndex < roadPaths.size(); ++pathIndex) {
            const QVector<QPointF> &sourcePath = roadPaths.at(pathIndex);
            if (sourcePath.size() < 2) {
                continue;
            }

            const int clampedStartIndex = qBound(0, startIndex, sourcePath.size() - 2);
            QVector<QPointF> path;
            path.reserve(sourcePath.size() - clampedStartIndex);
            for (int i = clampedStartIndex; i < sourcePath.size(); ++i) {
                path.push_back(sourcePath.at(i));
            }

            if (path.size() >= 2) {
                emit spawnRequested(static_cast<int>(MonsterType::Efreeti), path, false);
                spawned = true;
            }
        }
    }

    if (!spawned) {
        const QVector<QPointF> path = remainingPathFromCurrent();
        if (path.size() >= 2) {
            emit spawnRequested(static_cast<int>(MonsterType::Efreeti), path, false);
            spawned = true;
        }
    }

    if (spawned) {
        SoundManager::playBossEfreetiEvilLaugh();
    }
}

QPixmap BossEfreeti::createBossEfreetiPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("Boss_Efreeti_0001.png"),
                                  QSize(240, 232),
                                  QColor(190, 80, 45));
}

void BossEfreeti::setupCloud()
{
    const AnimationClip *cloudClip = AnimationManager::instance()->animation(
        QStringLiteral("Boss_Efreeti_cloud"));

    if (!cloudClip || !cloudClip->isValid()) {
        return;
    }

    m_cloudFrames = cloudClip->frames;
    m_cloudFrameIndex = 0;

    m_cloudItem = new QGraphicsPixmapItem(this);
    m_cloudItem->setPixmap(m_cloudFrames.first());
    m_cloudItem->setOffset(-m_cloudFrames.first().width() / 2.0,
                           -m_cloudFrames.first().height() / 2.0);
    m_cloudItem->setPos(0, 0);
    m_cloudItem->setZValue(-1);

    connect(&m_cloudTimer, &QTimer::timeout,
            this, &BossEfreeti::advanceCloudAnimation);
    m_cloudTimer.start(cloudClip->intervalMs);
}
