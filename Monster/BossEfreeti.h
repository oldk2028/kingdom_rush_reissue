#ifndef BOSS_EFREETI_H
#define BOSS_EFREETI_H

#include "Monster/BaseMonster.h"

#include <QPixmap>
#include <QTimer>

class QGraphicsPixmapItem;

class BossEfreeti : public BaseMonster
{
    Q_OBJECT

public:
    explicit BossEfreeti(const QVector<QPointF> &path,
                         const QVector<QVector<QVector<QPointF>>> &sonPaths = {},
                         QGraphicsItem *parent = nullptr);

protected:
    void onDeathStarted() override;
    void onStateChanged(MonsterState state) override;
    void onPauseChanged(bool paused) override;

private slots:
    void advanceCloudAnimation();
    void beginSkill();
    void summonEfreeti();

private:
    QPixmap createBossEfreetiPixmap() const;
    void setupCloud();

private:
    QVector<QVector<QVector<QPointF>>> m_sonPaths;
    QGraphicsPixmapItem *m_cloudItem;
    QVector<QPixmap> m_cloudFrames;
    int m_cloudFrameIndex;
    QTimer m_cloudTimer;
    QTimer m_skillTimer;
    QTimer m_summonTimer;
    int m_skillCastsRemaining;
    bool m_deathSoundPlayed;
    bool m_skillTimerWasActiveBeforePause;
    bool m_summonTimerWasActiveBeforePause;
    bool m_cloudTimerWasActiveBeforePause;
};

#endif
