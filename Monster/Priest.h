#ifndef PRIEST_H
#define PRIEST_H

#include "Monster/BaseMonster.h"

#include <QTimer>

class Priest : public BaseMonster
{
public:
    explicit Priest(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

protected:
    void onDeathStarted() override;
    void onPauseChanged(bool paused) override;

private:
    QPixmap createMonsterPixmap() const;
    void scheduleNextHeal(int delayMs);
    void tryHealAlly();
    void playHealEffect(BaseMonster *target) const;

private:
    QTimer m_healTimer;
    bool m_healTimerWasActiveBeforePause = false;
    int m_healTimerRemainingMs = 0;
};

#endif
