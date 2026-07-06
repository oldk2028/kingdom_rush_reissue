#ifndef NECR_BOLT_H
#define NECR_BOLT_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPixmap>
#include <QPointF>
#include <QTimer>
#include <QVector>

class NecrBolt : public Bullet
{
public:
    explicit NecrBolt(QGraphicsItem *parent = nullptr);

    void setFixedPath(const QPointF &startPoint,
                      const QPointF &endPoint,
                      int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

protected:
    void onHitTarget(BaseMonster *monster) override;

private:
    void advanceAnimationFrame();
    QPixmap currentFrame() const;
    QPixmap fallbackPixmap() const;
    BaseMonster *findHitMonster() const;
    void finishFlight();
    void spawnSkeletonAt(const QPointF &scenePoint);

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
};

#endif
