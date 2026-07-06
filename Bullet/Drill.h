#ifndef DRILL_H
#define DRILL_H

#include "Bullet/Bullet.h"

#include <QPixmap>
#include <QPointer>
#include <QTimer>
#include <QVector>

class Drill : public Bullet
{
public:
    explicit Drill(QGraphicsItem *parent = nullptr);

    void shoot() override;
    void setPaused(bool paused) override;

private:
    BaseMonster *findDrillTarget() const;
    void advanceAnimationFrame();
    void drillMonster();
    QPixmap fallbackPixmap() const;
    void applyFrame(const QPixmap &pixmap);

private:
    QVector<QPixmap> m_frames;
    int m_frameIndex;
    int m_intervalMs;
    QTimer m_animationTimer;
    QTimer m_hitTimer;
    bool m_animationTimerWasActiveBeforePause;
    bool m_hitTimerWasActiveBeforePause;
    QPointer<BaseMonster> m_monsterToBeDrilled;
    bool m_hitApplied;
};

#endif
