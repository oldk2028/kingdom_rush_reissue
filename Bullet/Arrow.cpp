#include "Bullet/Arrow.h"

#include "Data/GameManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QBrush>
#include <QColor>
#include <QLineF>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QPolygonF>
#include <QTimer>
#include <QtGlobal>
#include <QtMath>

Arrow::Arrow(QGraphicsItem *parent)
    : Bullet(parent),
    m_useBezierPath(false),
    m_durationMs(500),
    m_pausedAccumulatedMs(0),
    m_pauseStartedMs(-1)
{
    QPixmap pixmap = createArrowPixmap();
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setSpeed(520.0);
}

void Arrow::setBezierPath(const QPointF &startPoint,
                          const QPointF &controlPoint1,
                          const QPointF &controlPoint2,
                          const QPointF &endPoint,
                          int durationMs)
{
    m_useBezierPath = true;

    m_startPoint = startPoint;
    m_controlPoint1 = controlPoint1;
    m_controlPoint2 = controlPoint2;
    m_endPoint = endPoint;

    m_durationMs = qMax(1, durationMs);

    setPos(m_startPoint);
}

void Arrow::shoot()
{
    if (m_paused) {
        return;
    }

    SoundManager::playArrowRelease();

    if (!m_useBezierPath) {
        Bullet::shoot();
        return;
    }

    if (!m_moveTimer.isActive()) {
        m_elapsedTimer.restart();
        m_pausedAccumulatedMs = 0;
        m_pauseStartedMs = -1;
        m_moveTimer.start(16);
    }
}

void Arrow::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    if (paused && m_elapsedTimer.isValid()) {
        m_pauseStartedMs = m_elapsedTimer.elapsed();
    } else if (!paused && m_elapsedTimer.isValid() && m_pauseStartedMs >= 0) {
        m_pausedAccumulatedMs += m_elapsedTimer.elapsed() - m_pauseStartedMs;
        m_pauseStartedMs = -1;
    }

    Bullet::setPaused(paused);
}

void Arrow::moveStep()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!m_useBezierPath) {
        Bullet::moveStep();
        return;
    }

    if (!scene()) {
        removeBullet();
        return;
    }

    const qreal t = qBound<qreal>(
        0.0,
        static_cast<qreal>(m_elapsedTimer.elapsed() - m_pausedAccumulatedMs) / static_cast<qreal>(m_durationMs),
        1.0
        );

    const QPointF nextPoint = bezierPoint(t);
    const QPointF tangent = bezierTangent(t);

    setPos(nextPoint);

    if (!qFuzzyIsNull(tangent.x()) || !qFuzzyIsNull(tangent.y())) {
        setRotation(qRadiansToDegrees(qAtan2(tangent.y(), tangent.x())));
    }

    if (t >= 1.0) {
        finishBezierFlight();
    }
}

void Arrow::onHitTarget(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
        return;
    }

    monster->takeDamage(maxForce());
}

QPixmap Arrow::createArrowPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("arrow.png")) {
        const QPixmap pixmap = cache->frame("arrow.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(26, 8);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor(75, 45, 20), 2));
    painter.drawLine(QPointF(2, 4), QPointF(20, 4));

    painter.setBrush(QBrush(QColor(180, 180, 180)));
    painter.setPen(QPen(QColor(80, 80, 80), 1));
    painter.drawPolygon(QPolygonF{
        QPointF(20, 1),
        QPointF(25, 4),
        QPointF(20, 7)
    });

    painter.setBrush(QBrush(QColor(230, 230, 230)));
    painter.drawPolygon(QPolygonF{
        QPointF(2, 1),
        QPointF(7, 4),
        QPointF(2, 7)
    });

    return pixmap;
}

QPointF Arrow::bezierPoint(qreal t) const
{
    const qreal u = 1.0 - t;

    return u * u * u * m_startPoint
           + 3.0 * u * u * t * m_controlPoint1
           + 3.0 * u * t * t * m_controlPoint2
           + t * t * t * m_endPoint;
}

QPointF Arrow::bezierTangent(qreal t) const
{
    const qreal u = 1.0 - t;

    return 3.0 * u * u * (m_controlPoint1 - m_startPoint)
           + 6.0 * u * t * (m_controlPoint2 - m_controlPoint1)
           + 3.0 * t * t * (m_endPoint - m_controlPoint2);
}

void Arrow::finishBezierFlight()
{
    m_moveTimer.stop();

    BaseMonster *hitMonster = findHitMonster();

    if (hitMonster) {
        onHitTarget(hitMonster);
        removeBullet();
        return;
    }

    showMissDecal();
}

BaseMonster *Arrow::findHitMonster() const
{
    const QRectF arrowRect = sceneBoundingRect().adjusted(-8.0, -8.0, 8.0, 8.0);

    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        if (arrowRect.intersects(monster->sceneBoundingRect())) {
            return monster;
        }
    }

    BaseMonster *preferredTarget = target();

    if (preferredTarget && !preferredTarget->isDead() &&
        preferredTarget->canBeTargetedByTower()) {
        const qreal distance = QLineF(scenePos(), preferredTarget->centerPos()).length();

        if (distance <= 28.0) {
            return preferredTarget;
        }
    }

    return nullptr;
}

void Arrow::showMissDecal()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("decal_arrow.png")) {
        const QPixmap pixmap = cache->frame("decal_arrow.png");

        if (!pixmap.isNull()) {
            setPixmap(pixmap);
            setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
            setTransformationMode(Qt::SmoothTransformation);

            QTimer::singleShot(700, this, [this]() {
                removeBullet();
            });

            return;
        }
    }

    removeBullet();
}
