#ifndef BULLET_H
#define BULLET_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QPointer>
#include <QTimer>

class BaseMonster;

class Bullet : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit Bullet(QGraphicsItem *parent = nullptr);
    ~Bullet() override;

    void setMaxForce(int force);
    int maxForce() const;

    void setTarget(BaseMonster *target);
    BaseMonster *target() const;

    void setSpeed(qreal speed);
    qreal speed() const;

    virtual void shoot();
    virtual void setPaused(bool paused);
    bool isPaused() const;

protected slots:
    virtual void moveStep();

protected:
    virtual void onHitTarget(BaseMonster *monster);
    virtual void removeBullet();

protected:
    int m_maxForce;
    qreal m_speed;
    QPointer<BaseMonster> m_target;
    QTimer m_moveTimer;
    bool m_removing;
    bool m_paused;
    bool m_moveTimerWasActiveBeforePause;
};

#endif
