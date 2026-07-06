#ifndef MAGE_BOLT_H
#define MAGE_BOLT_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPixmap>
#include <QPointF>

class MageBolt : public Bullet
{
    Q_OBJECT

public:
    explicit MageBolt(QGraphicsItem *parent = nullptr);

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
    QPixmap createMageBoltPixmap() const;

    void finishFlight();
    BaseMonster *findHitMonster() const;

private:
    bool m_useFixedPath;
    QPointF m_startPoint;
    QPointF m_endPoint;
    int m_durationMs;
    QElapsedTimer m_elapsedTimer;
    qint64 m_pausedAccumulatedMs;
    qint64 m_pauseStartedMs;
};

#endif
