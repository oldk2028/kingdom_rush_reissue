#ifndef SHAMAN_H
#define SHAMAN_H

#include "Monster/BaseMonster.h"

#include <QTimer>

class Shaman : public BaseMonster
{
public:
    explicit Shaman(const QVector<QPointF> &path,
                    QGraphicsItem *parent = nullptr);

protected:
    void onDeathStarted() override;
    void onPauseChanged(bool paused) override;

private:
    QPixmap createMonsterPixmap() const;
    void scheduleNextAura(int delayMs);
    void tryCastMagicAura();
    void playBuffEffect(BaseMonster *target) const;

private:
    QTimer m_auraTimer;
    bool m_auraTimerWasActiveBeforePause = false;
    int m_auraTimerRemainingMs = 0;
};

#endif
