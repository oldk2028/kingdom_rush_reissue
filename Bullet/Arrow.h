#ifndef ARROW_H
#define ARROW_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPointF>

class Arrow : public Bullet
{
    Q_OBJECT

public:
    explicit Arrow(QGraphicsItem *parent = nullptr);

    void setBezierPath(const QPointF &startPoint,
                       const QPointF &controlPoint1,
                       const QPointF &controlPoint2,
                       const QPointF &endPoint,
                       int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

protected:
    void onHitTarget(BaseMonster *monster) override;

private:
    QPixmap createArrowPixmap() const;

    QPointF bezierPoint(qreal t) const;
    QPointF bezierTangent(qreal t) const;

    void finishBezierFlight();
    BaseMonster *findHitMonster() const;
    void showMissDecal();

private:
    bool m_useBezierPath;

    QPointF m_startPoint;
    QPointF m_controlPoint1;
    QPointF m_controlPoint2;
    QPointF m_endPoint;

    int m_durationMs;
    QElapsedTimer m_elapsedTimer;
    qint64 m_pausedAccumulatedMs;
    qint64 m_pauseStartedMs;
};

#endif
