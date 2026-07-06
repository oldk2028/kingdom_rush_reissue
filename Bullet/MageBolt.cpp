#include "Bullet/MageBolt.h"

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
#include <QPixmap>
#include <QRectF>
#include <QtGlobal>
#include <QtMath>

MageBolt::MageBolt(QGraphicsItem *parent)
    : Bullet(parent),
      m_useFixedPath(false),
      m_durationMs(250),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1)
{
    QPixmap pixmap = createMageBoltPixmap();
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setSpeed(650.0);
}

void MageBolt::setFixedPath(const QPointF &startPoint,
                            const QPointF &endPoint,
                            int durationMs)
{
    m_useFixedPath = true;
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);

    setPos(m_startPoint);
}

void MageBolt::shoot()
{
    if (m_paused) {
        return;
    }

    if (!m_useFixedPath) {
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

void MageBolt::setPaused(bool paused)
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

void MageBolt::moveStep()
{
    if (m_paused || m_removing) {
        return;
    }

    if (!m_useFixedPath) {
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

void MageBolt::onHitTarget(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
        return;
    }

    monster->takeDamage(maxForce());
}

QPixmap MageBolt::createMageBoltPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("magebolt_0001.png")) {
        const QPixmap pixmap = cache->frame("magebolt_0001.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(24, 14);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(130, 120, 255, 210)));
    painter.setPen(QPen(QColor(235, 235, 255), 2));
    painter.drawEllipse(QRectF(4, 3, 16, 8));

    painter.setPen(QPen(QColor(70, 55, 180, 190), 2));
    painter.drawLine(QPointF(2, 7), QPointF(22, 7));

    return pixmap;
}

void MageBolt::finishFlight()
{
    m_moveTimer.stop();

    BaseMonster *hitMonster = findHitMonster();

    if (hitMonster) {
        onHitTarget(hitMonster);
    }

    removeBullet();
}

BaseMonster *MageBolt::findHitMonster() const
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

        if (distance <= 30.0) {
            return preferredTarget;
        }
    }

    return nullptr;
}
