#include "Bullet/ArchMageBolt.h"

#include "Data/AnimationManager.h"
#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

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

ArchMageBolt::ArchMageBolt(QGraphicsItem *parent)
    : Bullet(parent),
      m_frameIndex(0),
      m_frameIntervalMs(40),
      m_animationTimerWasActiveBeforePause(false),
      m_moveMode(MoveMode::None),
      m_durationMs(500),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("proy_archbolt"));

    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_frameIntervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("proy_archbolt_0001.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("proy_archbolt_0001.png"));
            if (!pixmap.isNull()) {
                m_frames.push_back(pixmap);
            }
        }
    }

    if (m_frames.isEmpty()) {
        m_frames.push_back(createFallbackPixmap());
    }

    setPixmap(currentFrame());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setSpeed(650.0);

    connect(&m_animationTimer, &QTimer::timeout,
            this, &ArchMageBolt::advanceAnimationFrame);
    startRoundAnimation();
}

void ArchMageBolt::setFixedPath(const QPointF &startPoint,
                                const QPointF &endPoint,
                                int durationMs)
{
    beginTimedMove(MoveMode::Shoot, startPoint, endPoint, durationMs);
}

void ArchMageBolt::moveToChargePosition(const QPointF &endPoint, int durationMs)
{
    beginTimedMove(MoveMode::ChargeMove, scenePos(), endPoint, durationMs);
}

void ArchMageBolt::shoot()
{
    if (m_paused || m_removing || m_moveMode != MoveMode::Shoot) {
        return;
    }

    if (!m_moveTimer.isActive()) {
        m_elapsedTimer.restart();
        m_pausedAccumulatedMs = 0;
        m_pauseStartedMs = -1;
        m_moveTimer.start(16);
    }
}

void ArchMageBolt::setPaused(bool paused)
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

void ArchMageBolt::moveStep()
{
    if (m_paused || m_removing) {
        return;
    }

    if (m_moveMode == MoveMode::None) {
        m_moveTimer.stop();
        return;
    }

    if (m_moveMode == MoveMode::Shoot && !scene()) {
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

    if (t < 1.0) {
        return;
    }

    if (m_moveMode == MoveMode::ChargeMove) {
        m_moveTimer.stop();
        m_moveMode = MoveMode::None;
        return;
    }

    finishFlight();
}

void ArchMageBolt::onHitTarget(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
        return;
    }


    monster->takeDirectDamage(maxForce());
}

void ArchMageBolt::advanceAnimationFrame()
{
    if (m_paused || m_removing || m_frames.isEmpty()) {
        return;
    }

    m_frameIndex = (m_frameIndex + 1) % m_frames.size();
    const QPixmap frame = currentFrame();
    setPixmap(frame);
    setOffset(-frame.width() / 2.0, -frame.height() / 2.0);
}

void ArchMageBolt::startRoundAnimation()
{
    if (m_frames.isEmpty()) {
        return;
    }

    if (!m_animationTimer.isActive()) {
        m_animationTimer.start(m_frameIntervalMs);
    }
}

QPixmap ArchMageBolt::createFallbackPixmap() const
{
    QPixmap pixmap(26, 20);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(130, 120, 255, 215)));
    painter.setPen(QPen(QColor(245, 245, 255), 2));
    painter.drawEllipse(QRectF(3, 4, 20, 12));
    painter.setPen(QPen(QColor(70, 55, 190, 190), 2));
    painter.drawLine(QPointF(2, 10), QPointF(24, 10));

    return pixmap;
}

QPixmap ArchMageBolt::currentFrame() const
{
    if (m_frames.isEmpty()) {
        return createFallbackPixmap();
    }

    return m_frames.at(qBound(0, m_frameIndex, m_frames.size() - 1));
}

void ArchMageBolt::finishFlight()
{
    m_moveTimer.stop();

    BaseMonster *hitMonster = findHitMonster();
    if (hitMonster) {
        onHitTarget(hitMonster);
    }

    removeBullet();
}

BaseMonster *ArchMageBolt::findHitMonster() const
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
        if (distance <= 32.0) {
            return preferredTarget;
        }
    }

    return nullptr;
}

void ArchMageBolt::beginTimedMove(MoveMode mode,
                                  const QPointF &startPoint,
                                  const QPointF &endPoint,
                                  int durationMs)
{
    m_moveMode = mode;
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);

    setPos(m_startPoint);

    m_elapsedTimer.restart();
    m_pausedAccumulatedMs = 0;
    m_pauseStartedMs = -1;

    if (!m_paused) {
        m_moveTimer.start(16);
    }
}
