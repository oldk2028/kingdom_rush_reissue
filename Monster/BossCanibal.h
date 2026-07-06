#ifndef BOSS_CANIBAL_H
#define BOSS_CANIBAL_H

#include "Monster/BaseMonster.h"

#include <QPixmap>
#include <QPointF>
#include <QPointer>
#include <QTimer>
#include <QVector>

class QVariantAnimation;

class BossCanibal : public BaseMonster
{
    Q_OBJECT

public:
    explicit BossCanibal(const QVector<QPointF> &path,
                         const QVector<QVector<QVector<QPointF>>> &sonPaths = {},
                         QGraphicsItem *parent = nullptr);

protected:
    void onDeathStarted() override;
    void onPauseChanged(bool paused) override;

private slots:
    void beginSkill();
    void advanceSkillPhase();

private:
    enum class SkillPhase
    {
        Idle,
        SkillBefore,
        Jump,
        MoveToStage,
        SkillLoop,
        SkillBurstFinished,
        SkillAfter,
        ReturnToPath
    };

    QPixmap createBossCanibalPixmap() const;
    QVector<QPointF> pathSliceFromIndex(const QVector<QPointF> &sourcePath, int startIndex) const;
    bool prepareSkillReturnTarget(int skillCastIndex);
    void scheduleNextSkill();
    void spawnOffspringBurst();
    void finishSkill();
    void startPositionAnimation(const QPointF &target, int durationMs);
    void stopPositionAnimation();
    void stopSkillTimers();
    void rememberTimer(QTimer &timer, bool &wasActive, int &remainingMs);
    void restoreTimer(QTimer &timer, bool wasActive, int &remainingMs, int fallbackMs);

private:
    QVector<QVector<QVector<QPointF>>> m_sonPaths;
    QTimer m_skillTimer;
    QTimer m_phaseTimer;
    QPointer<QVariantAnimation> m_positionAnimation;
    QVector<QPointF> m_resumePath;
    QPointF m_resumePosition;
    SkillPhase m_skillPhase;
    int m_skillCastsRemaining;
    int m_skillBurstsDone;
    int m_resumePathIndex;
    bool m_inSkill;
    bool m_skillTimerWasActiveBeforePause;
    bool m_phaseTimerWasActiveBeforePause;
    int m_skillTimerRemainingMs;
    int m_phaseTimerRemainingMs;
};

#endif
