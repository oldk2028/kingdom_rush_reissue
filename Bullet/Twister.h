#ifndef TWISTER_H
#define TWISTER_H

#include "Bullet/Bullet.h"

#include <QElapsedTimer>
#include <QPixmap>
#include <QPointF>
#include <QTimer>
#include <QVector>

class Twister : public Bullet
{
    Q_OBJECT

public:
    explicit Twister(QGraphicsItem *parent = nullptr);

    void shoot() override;
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

private:
    enum class Phase
    {
        None,
        Create,
        Twist,
        End
    };

    void advanceAnimationFrame();
    void beginTwist();
    void beginEnd();
    void hitMonsters();
    void beginMoveTowardNearestMonster();

    BaseMonster *findNearestMonster() const;
    QVector<QPixmap> animationFrames(const QString &name,
                                     const QString &fallbackFrameName,
                                     const QSize &fallbackSize,
                                     const QColor &fallbackColor,
                                     const QString &fallbackLabel) const;
    void startAnimation(const QVector<QPixmap> &frames, bool loop);
    QPixmap fallbackPixmap(const QSize &size,
                           const QColor &color,
                           const QString &label) const;

private:
    QVector<QPixmap> m_createFrames;
    QVector<QPixmap> m_twistFrames;
    QVector<QPixmap> m_endFrames;
    QVector<QPixmap> m_currentFrames;
    int m_frameIndex;
    int m_frameIntervalMs;
    bool m_loopAnimation;
    Phase m_phase;

    QTimer m_animationTimer;
    QTimer m_hitTimer;
    QTimer m_chaseTimer;
    QTimer m_lifeTimer;

    bool m_animationTimerWasActiveBeforePause;
    bool m_hitTimerWasActiveBeforePause;
    bool m_chaseTimerWasActiveBeforePause;
    bool m_lifeTimerWasActiveBeforePause;
    int m_lifeRemainingMs;

    QPointF m_moveStartPoint;
    QPointF m_moveEndPoint;
    int m_moveDurationMs;
    bool m_moving;
    QElapsedTimer m_moveElapsedTimer;
    qint64 m_movePausedAccumulatedMs;
    qint64 m_movePauseStartedMs;
};

#endif
