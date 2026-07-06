#ifndef BOMB_H
#define BOMB_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPointF>

class Bomb : public Bullet
{
    Q_OBJECT

public:
    explicit Bomb(int level = 1, QGraphicsItem *parent = nullptr);

    void setBezierPath(const QPointF &startPoint,
                       const QPointF &endPoint,
                       int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

protected:
    void removeBullet() override;

private:
    QPixmap createBombPixmap(int level) const;
    QPointF bezierPoint(qreal t) const;
    QPointF bezierTangent(qreal t) const;

    void finishFlight();
    void applyAreaDamage();
    void playExplosionEffect() const;

private:
    int m_level;
    bool m_useBezierPath;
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
