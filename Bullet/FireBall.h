#ifndef FIRE_BALL_H
#define FIRE_BALL_H

#include "Bullet/Bullet.h"

#include <QPixmap>
#include <QPointF>
#include <QString>
#include <QTimer>
#include <QVector>

class QGraphicsPixmapItem;

class FireBall : public Bullet
{
public:
    explicit FireBall(QGraphicsItem *parent = nullptr);
    ~FireBall() override;

    void shoot(const QPointF &startPoint, const QPointF &impactPoint);
    void setPaused(bool paused) override;

protected slots:
    void moveStep() override;

protected:
    void removeBullet() override;

private:
    void explode();
    void startAnimation(const QString &animationName,
                        bool loop,
                        bool removeWhenFinished = false);
    void advanceAnimationFrame();
    void updateSmokeTrail();
    void clearSmokeItems();
    void applyFrame(const QPixmap &pixmap);

private:
    QPointF m_impactPoint;
    qreal m_fallSpeed;
    QVector<QPixmap> m_animationFrames;
    QVector<QPixmap> m_smokeFrames;
    QVector<QGraphicsPixmapItem *> m_smokeItems;
    QTimer m_animationTimer;
    QTimer m_smokeTimer;
    int m_animationFrameIndex;
    int m_smokeSpawnTick;
    bool m_animationLoops;
    bool m_removeWhenAnimationFinishes;
    bool m_exploded;
    bool m_animationTimerWasActiveBeforePause;
    bool m_smokeTimerWasActiveBeforePause;
};

#endif
