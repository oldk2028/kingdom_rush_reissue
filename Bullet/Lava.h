#ifndef LAVA_H
#define LAVA_H

#include "Bullet/Bullet.h"

#include <QTimer>

class Lava : public Bullet
{
public:
    explicit Lava(QGraphicsItem *parent = nullptr);

    void shoot() override;
    void setPaused(bool paused) override;

private:
    QPixmap lavaPixmap() const;
    QPixmap fallbackPixmap() const;
    void advanceFade();

private:
    QTimer m_fadeTimer;
    int m_fadeStep;
    bool m_fadeTimerWasActiveBeforePause;
};

#endif
