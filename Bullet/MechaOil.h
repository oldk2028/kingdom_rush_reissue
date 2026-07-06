#ifndef MECHA_OIL_H
#define MECHA_OIL_H

#include "Bullet/Bullet.h"

#include <QTimer>

class MechaOil : public Bullet
{
public:
    explicit MechaOil(QGraphicsItem *parent = nullptr);

    void shoot() override;
    void setPaused(bool paused) override;

private:
    QPixmap oilPixmap() const;
    QPixmap fallbackPixmap() const;
    void applySlow();
    void advanceFade();

private:
    QTimer m_lifeTimer;
    QTimer m_fadeTimer;
    int m_fadeStep;
    bool m_lifeTimerWasActiveBeforePause;
    bool m_fadeTimerWasActiveBeforePause;
};

#endif
