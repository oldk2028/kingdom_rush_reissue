#ifndef MECHA_BOMB_H
#define MECHA_BOMB_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPointF>

class MechaBomb : public Bullet
{
public:
    explicit MechaBomb(QGraphicsItem *parent = nullptr);

    void setBezierPath(const QPointF &startPoint,
                       const QPointF &endPoint,
                       int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

private:
    QPixmap bombPixmap() const;
    QPixmap fallbackPixmap() const;
    QPointF bezierPoint(qreal t) const;
    void finishFlight();
    void applyAreaDamage();
    void playExplosionEffect() const;

private:
    QPointF m_startPoint;
    QPointF m_controlPoint1;
    QPointF m_controlPoint2;
    QPointF m_endPoint;
    int m_durationMs;
    QElapsedTimer m_elapsedTimer;
    qint64 m_pausedAccumulatedMs;
    qint64 m_pauseStartedMs;
    bool m_hasExploded;
};

#endif
