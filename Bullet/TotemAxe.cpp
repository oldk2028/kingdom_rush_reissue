#include "Bullet/TotemAxe.h"

#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsScene>
#include <QLineF>
#include <QPainter>
#include <QPen>
#include <QPolygonF>
#include <QTimer>
#include <QtGlobal>

TotemAxe::TotemAxe(QGraphicsItem *parent)
    : Bullet(parent),
      m_durationMs(500),
      m_pausedAccumulatedMs(0),
      m_pauseStartedMs(-1)
{
    const QPixmap pixmap = createAxePixmap(QStringLiteral("TotemAxe_0001.png"));
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setRotation(90.0);
    setSpeed(520.0);
}

void TotemAxe::setFlightPath(const QPointF &startPoint,
                             const QPointF &endPoint,
                             int durationMs)
{
    m_startPoint = startPoint;
    m_endPoint = endPoint;
    m_durationMs = qMax(1, durationMs);
    setPos(m_startPoint);
}

void TotemAxe::shoot()
{
    if (m_paused) {
        return;
    }

    if (!m_moveTimer.isActive()) {
        m_elapsedTimer.restart();
        m_pausedAccumulatedMs = 0;
        m_pauseStartedMs = -1;
        m_moveTimer.start(16);
    }
}

void TotemAxe::setPaused(bool paused)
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

void TotemAxe::moveStep()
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
    setPos(nextPoint);
    setRotation(90.0 + 1080.0 * t);

    if (t >= 1.0) {
        finishFlight();
    }
}

QPixmap TotemAxe::createAxePixmap(const QString &frameName, bool missedFrame) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(26, 18);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor(60, 35, 20), 2));
    painter.drawLine(QPointF(4, 9), QPointF(22, 9));

    painter.setBrush(QBrush(missedFrame ? QColor(170, 170, 170)
                                        : QColor(210, 180, 120)));
    painter.setPen(QPen(QColor(65, 65, 65), 1));
    painter.drawPolygon(QPolygonF{
        QPointF(4, 3),
        QPointF(12, 9),
        QPointF(4, 15)
    });
    painter.drawPolygon(QPolygonF{
        QPointF(22, 3),
        QPointF(14, 9),
        QPointF(22, 15)
    });

    return pixmap;
}

BaseMonster *TotemAxe::findHitMonster() const
{
    const QRectF axeRect = sceneBoundingRect().adjusted(-8.0, -8.0, 8.0, 8.0);

    const auto monsters = GameManager::instance()->monsters();
    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        if (axeRect.intersects(monster->sceneBoundingRect())) {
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

void TotemAxe::finishFlight()
{
    m_moveTimer.stop();

    BaseMonster *monster = findHitMonster();
    if (monster) {

        monster->takeDirectDamage(maxForce());
        removeBullet();
        return;
    }

    showMissDecal();
}

void TotemAxe::showMissDecal()
{
    const QPixmap pixmap = createAxePixmap(QStringLiteral("TotemAxe_0002.png"), true);
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);

    QTimer::singleShot(700, this, [this]() {
        removeBullet();
    });
}
