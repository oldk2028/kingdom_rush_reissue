#ifndef VIOLET_TOTEM_H
#define VIOLET_TOTEM_H

#include "Bullet/Bullet.h"

#include <QPixmap>
#include <QVector>

class VioletTotem : public Bullet
{
public:
    explicit VioletTotem(QGraphicsItem *parent = nullptr);

    void shoot() override;
    void setPaused(bool paused) override;

private:
    void advanceFrame();
    void boom();
    QPixmap fallbackPixmap() const;

private:
    QVector<QPixmap> m_frames;
    int m_intervalMs;
    int m_frameIndex;
    bool m_boomed;
    QTimer m_animationTimer;
    bool m_animationTimerWasActiveBeforePause;
};

#endif
