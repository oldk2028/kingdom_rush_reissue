#include "Bullet/MechaBomb.h"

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
#include <QPolygonF>
#include <QRectF>
#include <QtGlobal>

namespace
{
constexpr qreal kMechaBombRadius = 50.0;
constexpr int kMechaBombDamage = 20;
}

MechaBomb::MechaBomb(QGraphicsItem *parent)
    : Bullet(parent),
      m_durationMs(500),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1),
      m_hasExploded(false)
{
    setMaxForce(kMechaBombDamage);

    const QPixmap pixmap = bombPixmap();
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setRotation(-360.0);
}

void MechaBomb::setBezierPath(const QPointF &startPoint,
                              const QPointF &endPoint,
                              int durationMs)
{
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);

    m_controlPoint1 = QPointF(m_startPoint.x(), m_startPoint.y() - 200.0);
    m_controlPoint2 = QPointF(m_endPoint.x(), m_endPoint.y() - 200.0);

    setPos(m_startPoint);
}

void MechaBomb::shoot()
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

void MechaBomb::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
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

void MechaBomb::moveStep()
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

    setPos(bezierPoint(t));
    setRotation(-360.0 + 900.0 * t);

    if (t >= 1.0) {
        finishFlight();
    }
}

QPixmap MechaBomb::bombPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(QStringLiteral("Bombs_0006.png"))) {
        const QPixmap pixmap = cache->frame(QStringLiteral("Bombs_0006.png"));
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return fallbackPixmap();
}

QPixmap MechaBomb::fallbackPixmap() const
{
    QPixmap pixmap(30, 26);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(65, 70, 75)));
    painter.setPen(QPen(QColor(30, 30, 30), 2));
    painter.drawEllipse(QRectF(5, 5, 20, 16));
    painter.setBrush(QBrush(QColor(230, 170, 60)));
    painter.drawEllipse(QRectF(18, 2, 7, 7));

    return pixmap;
}

QPointF MechaBomb::bezierPoint(qreal t) const
{
    const qreal u = 1.0 - t;
    const qreal tt = t * t;
    const qreal uu = u * u;
    const qreal uuu = uu * u;
    const qreal ttt = tt * t;

    return QPointF(uuu * m_startPoint.x()
                       + 3.0 * uu * t * m_controlPoint1.x()
                       + 3.0 * u * tt * m_controlPoint2.x()
                       + ttt * m_endPoint.x(),
                   uuu * m_startPoint.y()
                       + 3.0 * uu * t * m_controlPoint1.y()
                       + 3.0 * u * tt * m_controlPoint2.y()
                       + ttt * m_endPoint.y());
}

void MechaBomb::finishFlight()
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

void MechaBomb::applyAreaDamage()
{
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
            continue;
        }

        if (QLineF(m_endPoint, monster->centerPos()).length() <= kMechaBombRadius) {

            monster->takeDirectDamage(maxForce());
        }
    }
}

void MechaBomb::playExplosionEffect() const
{
    if (!scene()) {
        return;
    }

    EffectAnimationItem *effect = new EffectAnimationItem("MechaBomb");
    if (!effect->isValid()) {
        delete effect;
        effect = new EffectAnimationItem("bomb");
    }

    if (!effect->isValid()) {
        delete effect;
        return;
    }

    effect->setPos(m_endPoint);
    effect->setZValue(zValue() + 20.0);
    scene()->addItem(effect);
    effect->start(true);
}
