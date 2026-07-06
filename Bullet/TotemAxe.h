#ifndef TOTEM_AXE_H
#define TOTEM_AXE_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPointF>

class TotemAxe : public Bullet
{
public:
    explicit TotemAxe(QGraphicsItem *parent = nullptr);

    void setFlightPath(const QPointF &startPoint,
                       const QPointF &endPoint,
                       int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected:
    void moveStep() override;

private:
    QPixmap createAxePixmap(const QString &frameName,
                            bool missedFrame = false) const;
    BaseMonster *findHitMonster() const;
    void finishFlight();
    void showMissDecal();

private:
    QPointF m_startPoint;
    QPointF m_endPoint;
    int m_durationMs;
    QElapsedTimer m_elapsedTimer;
    qint64 m_pausedAccumulatedMs;
    qint64 m_pauseStartedMs;
};

#endif
