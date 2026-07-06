#ifndef SHIELD_H
#define SHIELD_H

#include "Monster/BaseMonster.h"

#include <QTimer>

class Shield : public BaseMonster
{
public:
    explicit Shield(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

protected:
    void onDeathStarted() override;
    void onPauseChanged(bool paused) override;

private:
    QPixmap createMonsterPixmap() const;
    void scheduleNextAura(int delayMs);
    void tryCastArmorAura();
    void playArmorEffect(BaseMonster *target) const;

private:
    QTimer m_auraTimer;
    bool m_auraTimerWasActiveBeforePause = false;
    int m_auraTimerRemainingMs = 0;
};

#endif
