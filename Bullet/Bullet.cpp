#include "Bullet/Bullet.h"

#include "Monster/BaseMonster.h"

#include <QGraphicsScene>
#include <QLineF>
#include <QtMath>

Bullet::Bullet(QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_maxForce(0),
    m_speed(420.0),
    m_target(nullptr),
    m_removing(false),
    m_paused(false),
    m_moveTimerWasActiveBeforePause(false)
{
    connect(&m_moveTimer, &QTimer::timeout,
            this, &Bullet::moveStep);
}

Bullet::~Bullet()
{
    m_moveTimer.stop();
}

void Bullet::setMaxForce(int force)
{
    m_maxForce = force;
}

int Bullet::maxForce() const
{
    return m_maxForce;
}

void Bullet::setTarget(BaseMonster *target)
{
    m_target = target;
}

BaseMonster *Bullet::target() const
{
    return m_target.data();
}

void Bullet::setSpeed(qreal speed)
{
    m_speed = speed;
}

qreal Bullet::speed() const
{
    return m_speed;
}

void Bullet::shoot()
{
    if (m_paused) {
        return;
    }

    if (!m_moveTimer.isActive()) {
        m_moveTimer.start(16);
    }
}

void Bullet::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_moveTimerWasActiveBeforePause = m_moveTimer.isActive();
        m_moveTimer.stop();
        return;
    }

    if (m_moveTimerWasActiveBeforePause && !m_moveTimer.isActive()) {
        m_moveTimer.start(16);
    }
}

bool Bullet::isPaused() const
{
    return m_paused;
}

void Bullet::moveStep()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!scene() || m_target.isNull() || m_target->isDead() ||
        !m_target->canBeTargetedByTower()) {
        removeBullet();
        return;
    }

    const QPointF currentPos = scenePos();
    const QPointF targetPos = m_target->centerPos();

    QLineF line(currentPos, targetPos);
    const qreal distance = line.length();

    if (distance <= 10.0) {
        onHitTarget(m_target.data());
        removeBullet();
        return;
    }

    if (distance <= 0.001) {
        return;
    }

    const qreal step = m_speed * 0.016;
    const qreal dx = targetPos.x() - currentPos.x();
    const qreal dy = targetPos.y() - currentPos.y();

    setPos(currentPos.x() + dx / distance * step,
           currentPos.y() + dy / distance * step);

    setRotation(qRadiansToDegrees(qAtan2(dy, dx)));
}

void Bullet::onHitTarget(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
        return;
    }

    monster->takeDamage(m_maxForce);
}

void Bullet::removeBullet()
{
    if (m_removing) {
        return;
    }

    m_removing = true;
    m_moveTimer.stop();

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}
