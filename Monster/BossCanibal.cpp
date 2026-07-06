#include "Monster/BossCanibal.h"

#include "Data/SoundManager.h"

#include <QAbstractAnimation>
#include <QColor>
#include <QEasingCurve>
#include <QSize>
#include <QVariantAnimation>
#include <QtGlobal>

namespace
{
constexpr int kFirstSkillDelayMs = 20000;
constexpr int kSkillIntervalMs = 50000;
constexpr int kSkillBeforeDurationMs = 5200;
constexpr int kJumpDurationMs = 560;
constexpr int kStageMoveDurationMs = 500;
constexpr int kSkillLoopDurationMs = 1840;
constexpr int kSkillAfterDurationMs = 360;
constexpr int kSkillCastCount = 2;
constexpr int kSkillBurstsPerSkill = 4;
constexpr int kFirstSkillAdvancePoints = 60;
constexpr int kSecondSkillResumeIndex = 100;

const QPointF kStageLeftPos(590.0, 491.0);
const QPointF kStageRightPos(680.0, 491.0);
}

BossCanibal::BossCanibal(const QVector<QPointF> &path,
                         const QVector<QVector<QVector<QPointF>>> &sonPaths,
                         QGraphicsItem *parent)
    : BaseMonster(path, parent),
      m_sonPaths(sonPaths),
      m_skillPhase(SkillPhase::Idle),
      m_skillCastsRemaining(kSkillCastCount),
      m_skillBurstsDone(0),
      m_resumePathIndex(0),
      m_inSkill(false),
      m_skillTimerWasActiveBeforePause(false),
      m_phaseTimerWasActiveBeforePause(false),
      m_skillTimerRemainingMs(0),
      m_phaseTimerRemainingMs(0)
{
    setMonsterType(MonsterType::BossCanibal);
    setIdleFrameName(QStringLiteral("CanibalBoos_0001.png"));
    setHealthBarColor(QColor(185, 65, 55));
    setMonsterPixmap(createBossCanibalPixmap());

    setMonsterStats(9999, 20.0, 1500, 80);
    setArmor(10);
    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);

    m_skillTimer.setSingleShot(true);
    m_phaseTimer.setSingleShot(true);

    connect(&m_skillTimer, &QTimer::timeout,
            this, &BossCanibal::beginSkill);
    connect(&m_phaseTimer, &QTimer::timeout,
            this, &BossCanibal::advanceSkillPhase);

    if (m_skillCastsRemaining > 0) {
        m_skillTimer.start(kFirstSkillDelayMs);
    }
}

void BossCanibal::onDeathStarted()
{
    SoundManager::playBossMonoDeath();
    stopSkillTimers();
    m_inSkill = false;
}

void BossCanibal::onPauseChanged(bool paused)
{
    if (paused) {
        rememberTimer(m_skillTimer,
                      m_skillTimerWasActiveBeforePause,
                      m_skillTimerRemainingMs);
        rememberTimer(m_phaseTimer,
                      m_phaseTimerWasActiveBeforePause,
                      m_phaseTimerRemainingMs);

        if (m_positionAnimation &&
            m_positionAnimation->state() == QAbstractAnimation::Running) {
            m_positionAnimation->pause();
        }
        return;
    }

    restoreTimer(m_skillTimer,
                 m_skillTimerWasActiveBeforePause,
                 m_skillTimerRemainingMs,
                 kSkillIntervalMs);
    restoreTimer(m_phaseTimer,
                 m_phaseTimerWasActiveBeforePause,
                 m_phaseTimerRemainingMs,
                 kSkillLoopDurationMs);

    if (m_positionAnimation &&
        m_positionAnimation->state() == QAbstractAnimation::Paused) {
        m_positionAnimation->resume();
    }
}

void BossCanibal::beginSkill()
{
    if (isDead() || m_inSkill || m_skillCastsRemaining <= 0) {
        return;
    }

    const int skillCastIndex = kSkillCastCount - m_skillCastsRemaining;
    --m_skillCastsRemaining;

    if (!prepareSkillReturnTarget(skillCastIndex)) {
        scheduleNextSkill();
        return;
    }

    m_inSkill = true;
    m_skillPhase = SkillPhase::SkillBefore;
    m_skillBurstsDone = 0;

    setCanBeBlockedBySoldier(false);
    setCanBeTargetedByTower(false);
    setHealthBarVisible(false);
    stopWalking();

    SoundManager::playBossMonoChestDrum();
    playTemporaryMonsterAnimation(QStringLiteral("Boss_Canibal_skill_before"), false, false);

    m_phaseTimer.start(kSkillBeforeDurationMs);
}

void BossCanibal::advanceSkillPhase()
{
    if (isDead() || !m_inSkill) {
        return;
    }

    switch (m_skillPhase) {
    case SkillPhase::SkillBefore:
        m_skillPhase = SkillPhase::Jump;
        playTemporaryMonsterAnimation(QStringLiteral("Boss_Canibal_jump"), false, false);
        m_phaseTimer.start(kJumpDurationMs);
        return;

    case SkillPhase::Jump:
        m_skillPhase = SkillPhase::MoveToStage;
        startPositionAnimation(kStageLeftPos, kStageMoveDurationMs);
        return;

    case SkillPhase::MoveToStage:
        m_skillPhase = SkillPhase::SkillLoop;
        advanceSkillPhase();
        return;

    case SkillPhase::SkillLoop: {
        if (m_skillBurstsDone >= kSkillBurstsPerSkill) {
            setPos(kStageLeftPos);
            setZValue(y() / 10.0);
            m_skillPhase = SkillPhase::SkillAfter;
            playTemporaryMonsterAnimation(QStringLiteral("Boss_Canibal_skill_after"), false, false);
            m_phaseTimer.start(kSkillAfterDurationMs);
            return;
        }

        const bool faceLeft = (m_skillBurstsDone % 2) == 1;
        playTemporaryMonsterAnimation(QStringLiteral("Boss_Canibal_skill"), faceLeft, false);
        m_skillPhase = SkillPhase::SkillBurstFinished;
        m_phaseTimer.start(kSkillLoopDurationMs);
        return;
    }

    case SkillPhase::SkillBurstFinished: {
        spawnOffspringBurst();
        ++m_skillBurstsDone;

        if (m_skillBurstsDone < kSkillBurstsPerSkill) {
            const QPointF nextPosition = (m_skillBurstsDone % 2) == 1
                                             ? kStageRightPos
                                             : kStageLeftPos;
            if (m_skillBurstsDone % 2 == 1) {
                SoundManager::playBossMonoChimps2();
            } else {
                SoundManager::playBossMonoChimps1();
            }
            setPos(nextPosition);
            setZValue(y() / 10.0);
        } else {
            SoundManager::playBossMonoChimps1();
            setPos(kStageLeftPos);
            setZValue(y() / 10.0);
        }

        m_skillPhase = SkillPhase::SkillLoop;
        advanceSkillPhase();
        return;
    }

    case SkillPhase::SkillAfter:
        m_skillPhase = SkillPhase::ReturnToPath;
        startPositionAnimation(m_resumePosition, kStageMoveDurationMs);
        return;

    case SkillPhase::ReturnToPath:
        finishSkill();
        return;

    case SkillPhase::Idle:
        return;
    }
}

void BossCanibal::spawnOffspringBurst()
{
    if (isDead() || !m_inSkill) {
        return;
    }

    bool spawned = false;

    for (const QVector<QVector<QPointF>> &roadPaths : m_sonPaths) {
        for (int pathIndex = 1; pathIndex < roadPaths.size(); ++pathIndex) {
            const QVector<QPointF> path = pathSliceFromIndex(roadPaths.at(pathIndex),
                                                             m_resumePathIndex);
            if (path.size() >= 2) {
                emit spawnRequested(static_cast<int>(MonsterType::CanibalOffspring), path, false);
                spawned = true;
            }
        }
    }

    if (!spawned) {
        const QVector<QPointF> path = pathSliceFromIndex(m_resumePath, m_resumePathIndex);
        if (path.size() >= 2) {
            emit spawnRequested(static_cast<int>(MonsterType::CanibalOffspring), path, false);
        }
    }
}

void BossCanibal::finishSkill()
{
    if (isDead()) {
        return;
    }

    prepareContinueFromPathIndex(m_resumePath, m_resumePathIndex);

    setCanBeBlockedBySoldier(true);
    setCanBeTargetedByTower(true);
    setHealthBarVisible(true);
    m_inSkill = false;
    m_skillPhase = SkillPhase::Idle;

    restartWalking();
    scheduleNextSkill();
}

QPixmap BossCanibal::createBossCanibalPixmap() const
{
    return monsterPixmapFromFrame(QStringLiteral("CanibalBoos_0001.png"),
                                  QSize(260, 220),
                                  QColor(185, 65, 55));
}

QVector<QPointF> BossCanibal::pathSliceFromIndex(const QVector<QPointF> &sourcePath, int startIndex) const
{
    QVector<QPointF> path;

    if (sourcePath.size() < 2) {
        return path;
    }

    const int boundedStartIndex = qBound(0,
                                         startIndex,
                                         static_cast<int>(sourcePath.size()) - 2);
    path.reserve(sourcePath.size() - boundedStartIndex);

    for (int i = boundedStartIndex; i < sourcePath.size(); ++i) {
        path.push_back(sourcePath.at(i));
    }

    return path;
}

bool BossCanibal::prepareSkillReturnTarget(int skillCastIndex)
{
    if (skillCastIndex == 1 &&
        !m_sonPaths.isEmpty() &&
        m_sonPaths.first().size() > 1 &&
        m_sonPaths.first().at(1).size() >= 2) {
        m_resumePath = m_sonPaths.first().at(1);
        m_resumePathIndex = qBound(0,
                                   kSecondSkillResumeIndex,
                                   static_cast<int>(m_resumePath.size()) - 2);
        m_resumePosition = m_resumePath.at(m_resumePathIndex);
        return true;
    }

    m_resumePath = currentPath();
    if (m_resumePath.size() < 2) {
        return false;
    }

    const int currentIndex = currentTargetPathIndex();
    m_resumePathIndex = qBound(0,
                               currentIndex + kFirstSkillAdvancePoints,
                               static_cast<int>(m_resumePath.size()) - 2);
    m_resumePosition = m_resumePath.at(m_resumePathIndex);
    return true;
}

void BossCanibal::scheduleNextSkill()
{
    if (!isDead() && m_skillCastsRemaining > 0) {
        m_skillTimer.start(kSkillIntervalMs);
    }
}

void BossCanibal::startPositionAnimation(const QPointF &target, int durationMs)
{
    stopPositionAnimation();

    QVariantAnimation *animation = new QVariantAnimation(this);
    m_positionAnimation = animation;
    animation->setStartValue(pos());
    animation->setEndValue(target);
    animation->setDuration(qMax(1, durationMs));
    animation->setEasingCurve(QEasingCurve::InOutQuad);

    connect(animation, &QVariantAnimation::valueChanged,
            this, [this](const QVariant &value) {
        if (isDead()) {
            return;
        }

        setPos(value.toPointF());
        setZValue(y() / 10.0);
    });

    connect(animation, &QVariantAnimation::finished,
            this, [this, animation]() {
        if (m_positionAnimation == animation) {
            m_positionAnimation.clear();
        }
        animation->deleteLater();

        if (isDead() || !m_inSkill) {
            return;
        }

        if (m_skillPhase == SkillPhase::MoveToStage ||
            m_skillPhase == SkillPhase::ReturnToPath) {
            advanceSkillPhase();
        }
    });

    animation->start();
}

void BossCanibal::stopPositionAnimation()
{
    if (!m_positionAnimation) {
        return;
    }

    QVariantAnimation *animation = m_positionAnimation.data();
    m_positionAnimation.clear();
    animation->stop();
    animation->deleteLater();
}

void BossCanibal::stopSkillTimers()
{
    m_skillTimer.stop();
    m_phaseTimer.stop();
    stopPositionAnimation();
}

void BossCanibal::rememberTimer(QTimer &timer, bool &wasActive, int &remainingMs)
{
    wasActive = timer.isActive();
    remainingMs = wasActive ? qMax(1, timer.remainingTime()) : 0;
    timer.stop();
}

void BossCanibal::restoreTimer(QTimer &timer,
                               bool wasActive,
                               int &remainingMs,
                               int fallbackMs)
{
    if (!wasActive || isDead()) {
        return;
    }

    timer.start(remainingMs > 0 ? remainingMs : fallbackMs);
    remainingMs = 0;
}
