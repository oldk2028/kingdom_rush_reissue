#include "Bullet/FireBall.h"

#include "Data/AnimationManager.h"
#include "Data/GameManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QLineF>
#include <QPointer>
#include <QtGlobal>

namespace
{
constexpr int kMoveIntervalMs = 16;
constexpr int kFallDurationMs = 500;
constexpr int kSmokeIntervalMs = 40;
constexpr int kSmokeLifetimeTicks = 10;
constexpr qreal kExplosionRadius = 50.0;
constexpr int kFireballDamage = 500;
}

FireBall::FireBall(QGraphicsItem *parent)
    : Bullet(parent),
      m_impactPoint(),
      m_fallSpeed(0.0),
      m_animationFrameIndex(0),
      m_smokeSpawnTick(0),
      m_animationLoops(false),
      m_removeWhenAnimationFinishes(false),
      m_exploded(false),
      m_animationTimerWasActiveBeforePause(false),
      m_smokeTimerWasActiveBeforePause(false)
{
    setMaxForce(kFireballDamage);
    setAcceptedMouseButtons(Qt::NoButton);
    setTransformationMode(Qt::SmoothTransformation);
    setRotation(90.0);
    setZValue(850.0);

    connect(&m_animationTimer, &QTimer::timeout,
            this, &FireBall::advanceAnimationFrame);
    connect(&m_smokeTimer, &QTimer::timeout,
            this, &FireBall::updateSmokeTrail);

    const AnimationClip *smokeClip =
        AnimationManager::instance()->animation(QStringLiteral("fireBall_smoke"));
    if (smokeClip && smokeClip->isValid()) {
        m_smokeFrames = smokeClip->frames;
    }

    startAnimation(QStringLiteral("fireBall_fire"), true);
}

FireBall::~FireBall()
{
    m_animationTimer.stop();
    m_smokeTimer.stop();
    clearSmokeItems();
}

void FireBall::shoot(const QPointF &startPoint, const QPointF &impactPoint)
{
    if (m_exploded) {
        return;
    }

    m_impactPoint = impactPoint;
    m_fallSpeed = QLineF(startPoint, impactPoint).length()
                  / (kFallDurationMs / 1000.0);
    setPos(startPoint);

    if (!m_smokeTimer.isActive()) {
        m_smokeTimer.start(kSmokeIntervalMs);
    }

    Bullet::shoot();
}

void FireBall::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        m_animationTimerWasActiveBeforePause = m_animationTimer.isActive();
        m_smokeTimerWasActiveBeforePause = m_smokeTimer.isActive();
        m_animationTimer.stop();
        m_smokeTimer.stop();
        Bullet::setPaused(true);
        return;
    }

    Bullet::setPaused(false);

    if (m_animationTimerWasActiveBeforePause && !m_animationFrames.isEmpty()) {
        m_animationTimer.start();
    }
    if (m_smokeTimerWasActiveBeforePause) {
        m_smokeTimer.start(kSmokeIntervalMs);
    }

    m_animationTimerWasActiveBeforePause = false;
    m_smokeTimerWasActiveBeforePause = false;
}

void FireBall::moveStep()
{
    if (isPaused() || m_exploded || m_removing) {
        return;
    }

    if (!scene()) {
        removeBullet();
        return;
    }

    const QPointF current = scenePos();
    QLineF line(current, m_impactPoint);
    const qreal distance = line.length();
    const qreal step = qMax<qreal>(1.0,
                                   m_fallSpeed * kMoveIntervalMs / 1000.0);

    if (distance <= step || distance <= 0.5) {
        setPos(m_impactPoint);
        explode();
        return;
    }

    const qreal dx = m_impactPoint.x() - current.x();
    const qreal dy = m_impactPoint.y() - current.y();
    setPos(current.x() + dx / distance * step,
           current.y() + dy / distance * step);
}

void FireBall::removeBullet()
{
    m_animationTimer.stop();
    m_smokeTimer.stop();
    clearSmokeItems();
    Bullet::removeBullet();
}

void FireBall::explode()
{
    if (m_exploded || m_removing) {
        return;
    }

    m_exploded = true;
    m_moveTimer.stop();
    setPos(m_impactPoint);
    setRotation(0.0);

    SoundManager::playFireballHit();

    bool hitMonster = false;
    const QVector<QPointer<BaseMonster>> monsters =
        GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monster : monsters) {
        if (!monster || monster->isDead()) {
            continue;
        }

        if (QLineF(m_impactPoint, monster->centerPos()).length() >
            kExplosionRadius) {
            continue;
        }

        hitMonster = true;
        monster->takeDamage(maxForce());
    }



    if (hitMonster) {
        SoundManager::playBomb();
    }

    startAnimation(QStringLiteral("fireBall_explosion"), false, true);
}

void FireBall::startAnimation(const QString &animationName,
                              bool loop,
                              bool removeWhenFinished)
{
    m_animationTimer.stop();
    m_animationFrames.clear();
    m_animationFrameIndex = 0;
    m_animationLoops = loop;
    m_removeWhenAnimationFinishes = removeWhenFinished;

    const AnimationClip *clip =
        AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        if (removeWhenFinished) {
            removeBullet();
        }
        return;
    }

    m_animationFrames = clip->frames;
    applyFrame(m_animationFrames.first());
    m_animationTimer.setInterval(clip->intervalMs);

    if (!isPaused()) {
        m_animationTimer.start();
    }
}

void FireBall::advanceAnimationFrame()
{
    if (isPaused() || m_animationFrames.isEmpty()) {
        return;
    }

    ++m_animationFrameIndex;

    if (m_animationFrameIndex >= m_animationFrames.size()) {
        if (m_animationLoops) {
            m_animationFrameIndex = 0;
        } else {
            m_animationTimer.stop();
            if (m_removeWhenAnimationFinishes) {
                removeBullet();
            }
            return;
        }
    }

    applyFrame(m_animationFrames.at(m_animationFrameIndex));
}

void FireBall::updateSmokeTrail()
{
    if (isPaused() || !scene()) {
        return;
    }

    for (int i = m_smokeItems.size() - 1; i >= 0; --i) {
        QGraphicsPixmapItem *item = m_smokeItems.at(i);
        if (!item) {
            m_smokeItems.removeAt(i);
            continue;
        }

        const int age = item->data(0).toInt() + 1;
        item->setData(0, age);
        QPointF smokeScenePos = item->data(1).toPointF();
        smokeScenePos.ry() -= 0.8;
        item->setData(1, smokeScenePos);
        item->setPos(mapFromScene(smokeScenePos));
        item->setOpacity(qMax<qreal>(0.0,
                                     1.0 - static_cast<qreal>(age)
                                               / kSmokeLifetimeTicks));

        if (!m_smokeFrames.isEmpty()) {
            const int frameIndex = qMin(
                age / 2,
                static_cast<int>(m_smokeFrames.size()) - 1);
            const QPixmap pixmap = m_smokeFrames.at(frameIndex);
            item->setPixmap(pixmap);
            item->setOffset(-pixmap.width() / 2.0,
                            -pixmap.height() / 2.0);
        }

        if (age < kSmokeLifetimeTicks) {
            continue;
        }

        delete item;
        m_smokeItems.removeAt(i);
    }

    if (m_exploded || m_smokeFrames.isEmpty()) {
        if (m_smokeItems.isEmpty()) {
            m_smokeTimer.stop();
        }
        return;
    }

    ++m_smokeSpawnTick;
    if (m_smokeSpawnTick % 2 != 0) {
        return;
    }

    QGraphicsPixmapItem *smoke =
        new QGraphicsPixmapItem(m_smokeFrames.first(), this);
    const QPixmap pixmap = m_smokeFrames.first();
    smoke->setOffset(-pixmap.width() / 2.0,
                     -pixmap.height() / 2.0);
    const QPointF smokeScenePos = scenePos() + QPointF(0.0, -12.0);
    smoke->setData(1, smokeScenePos);
    smoke->setPos(mapFromScene(smokeScenePos));
    smoke->setZValue(-1.0);
    smoke->setFlag(QGraphicsItem::ItemIgnoresTransformations, true);
    smoke->setOpacity(0.9);
    smoke->setData(0, 0);
    smoke->setAcceptedMouseButtons(Qt::NoButton);
    m_smokeItems.push_back(smoke);
}

void FireBall::clearSmokeItems()
{
    for (QGraphicsPixmapItem *item : m_smokeItems) {
        if (!item) {
            continue;
        }

        delete item;
    }

    m_smokeItems.clear();
}

void FireBall::applyFrame(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
}
