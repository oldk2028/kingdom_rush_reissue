#include "Bullet/Bomb.h"

#include "Data/GameManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"
#include "Sprite/EffectAnimationItem.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsScene>
#include <QLineF>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QPixmap>
#include <QRectF>
#include <QtGlobal>
#include <QtMath>

namespace
{
constexpr qreal kBombExplosionRadius = 50.0;
}

Bomb::Bomb(int level, QGraphicsItem *parent)
    : Bullet(parent),
      m_level(level),
      m_useBezierPath(false),
      m_durationMs(1000),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1),
      m_hasExploded(false)
{
    switch (m_level) {
    case 1:
        setMaxForce(20);
        break;
    case 2:
        setMaxForce(30);
        break;
    case 3:
        setMaxForce(40);
        break;
    default:
        setMaxForce(30);
        break;
    }

    const QPixmap pixmap = createBombPixmap(m_level);
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
}

void Bomb::setBezierPath(const QPointF &startPoint,
                         const QPointF &endPoint,
                         int durationMs)
{
    m_useBezierPath = true;
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);



    m_controlPoint1 = QPointF(m_startPoint.x(), m_startPoint.y() - 200.0);
    m_controlPoint2 = QPointF(m_endPoint.x(), m_endPoint.y() - 200.0);

    setPos(m_startPoint);
}

void Bomb::shoot()
{
    if (m_paused) {
        return;
    }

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

void Bomb::setPaused(bool paused)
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

void Bomb::moveStep()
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
        1.0);

    setPos(bezierPoint(t));

    const QPointF tangent = bezierTangent(t);
    if (!qFuzzyIsNull(tangent.x()) || !qFuzzyIsNull(tangent.y())) {
        setRotation(qRadiansToDegrees(qAtan2(tangent.y(), tangent.x())));
    }

    if (t >= 1.0) {
        finishFlight();
    }
}

void Bomb::removeBullet()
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

QPixmap Bomb::createBombPixmap(int level) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    QString frameName;
    switch (level) {
    case 1:
        frameName = "bombs_0001.png";
        break;
    case 2:
        frameName = "bombs_0002.png";
        break;
    case 3:
        frameName = "bombs_0003.png";
        break;
    default:
        frameName = "bombs_0006.png";
        break;
    }

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(20, 20);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(60, 55, 50)));
    painter.setPen(QPen(QColor(30, 25, 22), 2));
    painter.drawEllipse(QRectF(3, 4, 14, 14));

    painter.setPen(QPen(QColor(255, 170, 60), 2));
    painter.drawLine(QPointF(13, 5), QPointF(18, 1));

    return pixmap;
}

QPointF Bomb::bezierPoint(qreal t) const
{
    const qreal u = 1.0 - t;
    const qreal startWeight = u * u * u;
    const qreal control1Weight = 3.0 * u * u * t;
    const qreal control2Weight = 3.0 * u * t * t;
    const qreal endWeight = t * t * t;

    return QPointF(startWeight * m_startPoint.x()
                       + control1Weight * m_controlPoint1.x()
                       + control2Weight * m_controlPoint2.x()
                       + endWeight * m_endPoint.x(),
                   startWeight * m_startPoint.y()
                       + control1Weight * m_controlPoint1.y()
                       + control2Weight * m_controlPoint2.y()
                       + endWeight * m_endPoint.y());
}

QPointF Bomb::bezierTangent(qreal t) const
{
    const qreal u = 1.0 - t;

    const QPointF first = m_controlPoint1 - m_startPoint;
    const QPointF second = m_controlPoint2 - m_controlPoint1;
    const QPointF third = m_endPoint - m_controlPoint2;

    return QPointF(3.0 * u * u * first.x()
                       + 6.0 * u * t * second.x()
                       + 3.0 * t * t * third.x(),
                   3.0 * u * u * first.y()
                       + 6.0 * u * t * second.y()
                       + 3.0 * t * t * third.y());
}

void Bomb::finishFlight()
{
    if (m_hasExploded) {
        return;
    }

    m_hasExploded = true;
    m_moveTimer.stop();

    setPos(m_endPoint);

    applyAreaDamage();
    SoundManager::playBomb();
    playExplosionEffect();
    removeBullet();
}

void Bomb::applyAreaDamage()
{
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        const qreal distance = QLineF(m_endPoint, monster->centerPos()).length();

        if (distance <= kBombExplosionRadius) {
            monster->takeDamage(maxForce());
        }
    }
}

void Bomb::playExplosionEffect() const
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
