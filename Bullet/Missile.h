#ifndef MISSILE_H
#define MISSILE_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPixmap>
#include <QPointF>
#include <QTimer>
#include <QVector>

class Missile : public Bullet
{
public:
    explicit Missile(QGraphicsItem *parent = nullptr);

    void setFixedPath(BaseMonster *monster,
                      const QPointF &startPoint,
                      const QPointF &endPoint,
                      int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

private:
    void advanceAnimationFrame();
    void finishFlight();
    void playExplosionEffect() const;
    QPixmap currentFrame() const;
    QPixmap fallbackPixmap() const;

private:
    QVector<QPixmap> m_frames;
    int m_frameIndex;
    int m_frameIntervalMs;
    QTimer m_animationTimer;
    bool m_animationTimerWasActiveBeforePause;

    QPointF m_startPoint;
    QPointF m_endPoint;
    int m_durationMs;
    QElapsedTimer m_elapsedTimer;
    qint64 m_pausedAccumulatedMs;
    qint64 m_pauseStartedMs;
    bool m_hasExploded;
};

#endif
