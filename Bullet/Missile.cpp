#include "Bullet/Missile.h"

#include "Data/AnimationManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"
#include "Sprite/EffectAnimationItem.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsScene>
#include <QPainter>
#include <QPen>
#include <QRectF>
#include <QtGlobal>
#include <QtMath>

namespace
{
constexpr int kMissileDamage = 100;
}

Missile::Missile(QGraphicsItem *parent)
    : Bullet(parent),
      m_frameIndex(0),
      m_frameIntervalMs(30),
      m_animationTimerWasActiveBeforePause(false),
      m_durationMs(1000),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1),
      m_hasExploded(false)
{
    setMaxForce(kMissileDamage);

    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("Mecha_missile"));
    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_frameIntervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("mech_missile_0106.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("mech_missile_0106.png"));
            if (!pixmap.isNull()) {
                m_frames.push_back(pixmap);
            }
        }
    }

    if (m_frames.isEmpty()) {
        m_frames.push_back(fallbackPixmap());
    }

    setPixmap(currentFrame());
    setOffset(-pixmap().width() / 2.0,
              -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);

    connect(&m_animationTimer, &QTimer::timeout,
            this, [this]() { advanceAnimationFrame(); });
}

void Missile::setFixedPath(BaseMonster *monster,
                           const QPointF &startPoint,
                           const QPointF &endPoint,
                           int durationMs)
{
    setTarget(monster);
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);
    setPos(m_startPoint);

    const QPointF direction = m_endPoint - m_startPoint;
    if (!qFuzzyIsNull(direction.x()) || !qFuzzyIsNull(direction.y())) {
        setRotation(qRadiansToDegrees(qAtan2(direction.y(), direction.x())));
    }
}

void Missile::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!m_moveTimer.isActive()) {
        m_elapsedTimer.restart();
        m_pausedAccumulatedMs = 0;
        m_pauseStartedMs = -1;
        m_animationTimer.start(m_frameIntervalMs);
        m_moveTimer.start(16);
    }
}

void Missile::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    if (paused) {
        m_animationTimerWasActiveBeforePause = m_animationTimer.isActive();
        m_animationTimer.stop();

        if (m_elapsedTimer.isValid()) {
            m_pauseStartedMs = m_elapsedTimer.elapsed();
        }

        Bullet::setPaused(true);
        return;
    }

    if (m_elapsedTimer.isValid() && m_pauseStartedMs >= 0) {
        m_pausedAccumulatedMs += m_elapsedTimer.elapsed() - m_pauseStartedMs;
        m_pauseStartedMs = -1;
    }

    Bullet::setPaused(false);

    if (m_animationTimerWasActiveBeforePause && !m_animationTimer.isActive()) {
        m_animationTimer.start(m_frameIntervalMs);
    }
}

void Missile::moveStep()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!scene()) {
        removeBullet();
        return;
    }

    const qreal elapsed = static_cast<qreal>(m_elapsedTimer.elapsed() - m_pausedAccumulatedMs);
    const qreal t = qBound<qreal>(0.0, elapsed / static_cast<qreal>(m_durationMs), 1.0);

    setPos(m_startPoint + (m_endPoint - m_startPoint) * t);

    if (t >= 1.0) {
        finishFlight();
    }
}

void Missile::advanceAnimationFrame()
{
    if (m_paused || m_removing || m_frames.isEmpty()) {
        return;
    }

    m_frameIndex = (m_frameIndex + 1) % m_frames.size();
    const QPixmap frame = currentFrame();
    setPixmap(frame);
    setOffset(-frame.width() / 2.0,
              -frame.height() / 2.0);
}

void Missile::finishFlight()
{
    if (m_hasExploded) {
        return;
    }

    m_hasExploded = true;
    m_moveTimer.stop();
    m_animationTimer.stop();

    BaseMonster *monster = target();
    if (monster && !monster->isDead() && monster->canBeTargetedByTower()) {

        monster->takeDamage(maxForce());
    }

    SoundManager::playBomb();
    playExplosionEffect();
    removeBullet();
}

void Missile::playExplosionEffect() const
{
    if (!scene()) {
        return;
    }

    EffectAnimationItem *effect = new EffectAnimationItem("bomb");
    if (!effect->isValid()) {
        delete effect;
        return;
    }

    effect->setPos(m_endPoint);
    effect->setZValue(zValue() + 20.0);
    scene()->addItem(effect);
    effect->start(true);
}

QPixmap Missile::currentFrame() const
{
    if (m_frames.isEmpty()) {
        return fallbackPixmap();
    }

    return m_frames.at(qBound(0, m_frameIndex, m_frames.size() - 1));
}

QPixmap Missile::fallbackPixmap() const
{
    QPixmap pixmap(36, 16);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(200, 190, 120)));
    painter.setPen(QPen(QColor(70, 65, 45), 2));
    painter.drawRoundedRect(QRectF(4, 4, 24, 8), 4, 4);
    painter.setBrush(QBrush(QColor(230, 80, 40)));
    painter.drawEllipse(QRectF(0, 5, 7, 6));

    return pixmap;
}
