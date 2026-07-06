#ifndef ARCH_MAGE_BOLT_H
#define ARCH_MAGE_BOLT_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPixmap>
#include <QPointF>
#include <QTimer>
#include <QVector>

class ArchMageBolt : public Bullet
{
    Q_OBJECT

public:
    explicit ArchMageBolt(QGraphicsItem *parent = nullptr);

    void setFixedPath(const QPointF &startPoint,
                      const QPointF &endPoint,
                      int durationMs);
    void moveToChargePosition(const QPointF &endPoint, int durationMs);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

protected:
    void onHitTarget(BaseMonster *monster) override;

private:
    enum class MoveMode
    {
        None,
        ChargeMove,
        Shoot
    };

    void advanceAnimationFrame();
    void startRoundAnimation();
    QPixmap createFallbackPixmap() const;
    QPixmap currentFrame() const;

    void finishFlight();
    BaseMonster *findHitMonster() const;
    void beginTimedMove(MoveMode mode,
                        const QPointF &startPoint,
                        const QPointF &endPoint,
                        int durationMs);

private:
    QVector<QPixmap> m_frames;
    int m_frameIndex;
    int m_frameIntervalMs;
    QTimer m_animationTimer;
    bool m_animationTimerWasActiveBeforePause;

    MoveMode m_moveMode;
    QPointF m_startPoint;
    QPointF m_endPoint;
    int m_durationMs;
    QElapsedTimer m_elapsedTimer;
    qint64 m_pausedAccumulatedMs;
    qint64 m_pauseStartedMs;
};

#endif
