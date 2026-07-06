#ifndef REINFORCE_SOLDIER_H
#define REINFORCE_SOLDIER_H

#include "Soldier/BaseSoldier.h"

#include <QTimer>

class ReinforceSoldier : public BaseSoldier
{
    Q_OBJECT

public:
    enum class Variant
    {
        Spearman,
        Swordsman
    };

    explicit ReinforceSoldier(Variant variant,
                              QGraphicsItem *parent = nullptr);
    ~ReinforceSoldier() override;



    void startLifetime();
    void setPaused(bool paused) override;

protected:
    QString idleFrameName() const override;
    QString runAnimationName() const override;
    QString attackAnimationName() const override;
    QString deathAnimationName() const override;
    bool removeAfterDeath() const override;

private:
    QPixmap createSoldierPixmap() const;
    void leaveBattlefield();
    void advanceDepartureFade();

private:
    Variant m_variant;
    QTimer m_lifetimeTimer;
    QTimer m_departureTimer;
    int m_lifetimeRemainingMs;
    int m_departureStep;
    bool m_lifetimeWasActiveBeforePause;
    bool m_departureWasActiveBeforePause;
    bool m_departing;
};

#endif
