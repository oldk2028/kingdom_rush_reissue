#include "Bullet/NecrBolt.h"

#include "Data/AnimationManager.h"
#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"
#include "Soldier/Skeleton.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsScene>
#include <QLineF>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QRectF>
#include <QtGlobal>
#include <QtMath>

NecrBolt::NecrBolt(QGraphicsItem *parent)
    : Bullet(parent),
      m_frameIndex(0),
      m_frameIntervalMs(40),
      m_animationTimerWasActiveBeforePause(false),
      m_durationMs(500),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("NecrBolt"));

    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_frameIntervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("necromancer_bolt_0001.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("necromancer_bolt_0001.png"));
            if (!pixmap.isNull()) {
                m_frames.push_back(pixmap);
            }
        }
    }

    if (m_frames.isEmpty()) {
        m_frames.push_back(fallbackPixmap());
    }

    setPixmap(currentFrame());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setSpeed(620.0);

    connect(&m_animationTimer, &QTimer::timeout,
            this, &NecrBolt::advanceAnimationFrame);
    m_animationTimer.start(m_frameIntervalMs);
}

void NecrBolt::setFixedPath(const QPointF &startPoint,
                            const QPointF &endPoint,
                            int durationMs)
{
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);
    setPos(m_startPoint);
}

void NecrBolt::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!m_moveTimer.isActive()) {
        m_elapsedTimer.restart();
        m_pausedAccumulatedMs = 0;
        m_pauseStartedMs = -1;
        m_moveTimer.start(16);
    }
}

void NecrBolt::setPaused(bool paused)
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

void NecrBolt::moveStep()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!scene()) {
        removeBullet();
        return;
    }

    const qreal t = qBound<qreal>(
        0.0,
        static_cast<qreal>(m_elapsedTimer.elapsed() - m_pausedAccumulatedMs) /
            static_cast<qreal>(m_durationMs),
        1.0);

    const QPointF nextPoint = m_startPoint + (m_endPoint - m_startPoint) * t;
    const QPointF direction = m_endPoint - m_startPoint;

    setPos(nextPoint);

    if (!qFuzzyIsNull(direction.x()) || !qFuzzyIsNull(direction.y())) {
        setRotation(qRadiansToDegrees(qAtan2(direction.y(), direction.x())));
    }

    if (t >= 1.0) {
        finishFlight();
    }
}

void NecrBolt::onHitTarget(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
        return;
    }

    const QPointF skeletonScenePos = monster->centerPos();
    const bool wasAlive = !monster->isDead();


    monster->takeDirectDamage(maxForce());

    if (wasAlive && monster->isDead()) {
        spawnSkeletonAt(skeletonScenePos);
    }
}

void NecrBolt::advanceAnimationFrame()
{
    if (m_paused || m_removing || m_frames.isEmpty()) {
        return;
    }

    m_frameIndex = (m_frameIndex + 1) % m_frames.size();
    const QPixmap frame = currentFrame();
    setPixmap(frame);
    setOffset(-frame.width() / 2.0, -frame.height() / 2.0);
}

QPixmap NecrBolt::currentFrame() const
{
    if (m_frames.isEmpty()) {
        return fallbackPixmap();
    }

    return m_frames.at(qBound(0, m_frameIndex, m_frames.size() - 1));
}

QPixmap NecrBolt::fallbackPixmap() const
{
    QPixmap pixmap(24, 20);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(90, 230, 155, 220)));
    painter.setPen(QPen(QColor(30, 120, 70), 2));
    painter.drawEllipse(QRectF(3, 3, 18, 14));
    painter.setPen(QPen(QColor(230, 255, 230), 2));
    painter.drawLine(QPointF(3, 10), QPointF(21, 10));

    return pixmap;
}

BaseMonster *NecrBolt::findHitMonster() const
{
    const QRectF boltRect = sceneBoundingRect().adjusted(-8.0, -8.0, 8.0, 8.0);

    const auto monsters = GameManager::instance()->monsters();
    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        if (boltRect.intersects(monster->sceneBoundingRect())) {
            return monster;
        }
    }

    BaseMonster *preferredTarget = target();
    if (preferredTarget && !preferredTarget->isDead() &&
        preferredTarget->canBeTargetedByTower()) {
        const qreal distance = QLineF(scenePos(), preferredTarget->centerPos()).length();
        if (distance <= 36.0) {
            return preferredTarget;
        }
    }

    return nullptr;
}

void NecrBolt::finishFlight()
{
    m_moveTimer.stop();

    BaseMonster *monster = findHitMonster();
    if (monster) {
        onHitTarget(monster);
    }

    removeBullet();
}

void NecrBolt::spawnSkeletonAt(const QPointF &scenePoint)
{
    if (!scene()) {
        return;
    }

    Skeleton *skeleton = new Skeleton(scenePoint);
    skeleton->setZValue(scenePoint.y() / 10.0 + 45.0);
    scene()->addItem(skeleton);
    skeleton->startBirth();
}
