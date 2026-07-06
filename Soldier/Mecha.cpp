#include "Soldier/Mecha.h"

#include "Bullet/MechaBomb.h"
#include "Bullet/MechaOil.h"
#include "Bullet/Missile.h"
#include "Data/AnimationManager.h"
#include "Data/GameManager.h"
#include "Data/SoundManager.h"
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
#include <QSize>
#include <QTimer>
#include <QTransform>
#include <memory>

namespace
{
constexpr int kMechaActionIntervalMs = 1500;
constexpr int kMechaOilCooldownMs = 10000;
constexpr qreal kMechaAttackRadius = 200.0;
constexpr qreal kMechaMoveSpeed = 90.0;
constexpr int kMechaBombFlightMs = 500;
constexpr int kMechaMissileFlightMs = 1000;
}

Mecha::Mecha(const QPointF &towerSceneCenter, QGraphicsItem *parent)
    : QObject(),
      QGraphicsPixmapItem(parent),
      m_towerSceneCenter(towerSceneCenter),
      m_paused(false),
      m_moving(false),
      m_facingRight(true),
      m_canDropOil(true),
      m_body(nullptr),
      m_oilLayer(nullptr),
      m_actionTimerWasActiveBeforePause(false),
      m_moveTimerWasActiveBeforePause(false),
      m_oilCooldownTimerWasActiveBeforePause(false),
      m_bodyAnimationTimerWasActiveBeforePause(false),
      m_oilAnimationTimerWasActiveBeforePause(false)
{
    QPixmap transparent(96, 96);
    transparent.fill(Qt::transparent);
    setPixmap(transparent);
    setOffset(-transparent.width() / 2.0,
              -transparent.height() / 2.0);
    setAcceptedMouseButtons(Qt::NoButton);

    m_body = new QGraphicsPixmapItem(this);
    m_body->setTransformationMode(Qt::SmoothTransformation);
    m_body->setZValue(2.0);
    applyBodyFrame(frameOrFallback(QStringLiteral("Mecha_0001.png"),
                                   QSize(86, 86),
                                   QColor(95, 115, 120),
                                   QStringLiteral("ME")));

    m_oilLayer = new QGraphicsPixmapItem(this);
    m_oilLayer->setTransformationMode(Qt::SmoothTransformation);
    m_oilLayer->setZValue(1.0);
    m_oilLayer->setVisible(false);
    applyOilFrame(frameOrFallback(QStringLiteral("Mecha_Shitting_0001.png"),
                                  QSize(86, 86),
                                  QColor(90, 110, 70),
                                  QStringLiteral("OIL")));

    connect(&m_actionTimer, &QTimer::timeout,
            this, [this]() { actionTick(); });
    connect(&m_moveTimer, &QTimer::timeout,
            this, [this]() { moveStep(); });

    m_oilCooldownTimer.setSingleShot(true);
    connect(&m_oilCooldownTimer, &QTimer::timeout,
            this, [this]() { m_canDropOil = true; });
}

Mecha::~Mecha()
{
    m_actionTimer.stop();
    m_moveTimer.stop();
    m_oilCooldownTimer.stop();
    stopBodyAnimation();
    stopOilAnimation();
}

void Mecha::start()
{
    if (m_paused) {
        return;
    }

    playBodyAnimation(QStringLiteral("Mecha_walk"), true);
    startActionTimer();
}

void Mecha::runToLocation(const QPointF &scenePoint)
{
    beginMove(scenePoint);
}

void Mecha::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_actionTimerWasActiveBeforePause = m_actionTimer.isActive();
        m_moveTimerWasActiveBeforePause = m_moveTimer.isActive();
        m_oilCooldownTimerWasActiveBeforePause = m_oilCooldownTimer.isActive();
        m_bodyAnimationTimerWasActiveBeforePause =
            m_bodyAnimationTimer && m_bodyAnimationTimer->isActive();
        m_oilAnimationTimerWasActiveBeforePause =
            m_oilAnimationTimer && m_oilAnimationTimer->isActive();

        m_actionTimer.stop();
        m_moveTimer.stop();
        m_oilCooldownTimer.stop();

        if (m_bodyAnimationTimer) {
            m_bodyAnimationTimer->stop();
        }
        if (m_oilAnimationTimer) {
            m_oilAnimationTimer->stop();
        }
        return;
    }

    if (m_actionTimerWasActiveBeforePause) {
        m_actionTimer.start(kMechaActionIntervalMs);
    }
    if (m_moveTimerWasActiveBeforePause) {
        m_moveTimer.start(16);
    }
    if (m_oilCooldownTimerWasActiveBeforePause && !m_canDropOil) {
        m_oilCooldownTimer.start(kMechaOilCooldownMs);
    }
    if (m_bodyAnimationTimerWasActiveBeforePause && m_bodyAnimationTimer) {
        m_bodyAnimationTimer->start();
    }
    if (m_oilAnimationTimerWasActiveBeforePause && m_oilAnimationTimer) {
        m_oilAnimationTimer->start();
    }
}

bool Mecha::isPaused() const
{
    return m_paused;
}

void Mecha::removeMecha()
{
    m_actionTimer.stop();
    m_moveTimer.stop();
    m_oilCooldownTimer.stop();
    stopBodyAnimation();
    stopOilAnimation();

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}

void Mecha::actionTick()
{
    if (m_paused || m_moving || !scene()) {
        return;
    }

    int nearbyCount = 0;
    BaseMonster *nearest = nearestGroundMonster(&nearbyCount);

    if (m_canDropOil && nearbyCount >= 3) {
        dropOil();
        return;
    }

    if (nearest && !nearest->isDead()) {
        throwBombAt(nearest);
        return;
    }

    BaseMonster *far = farMonster();
    if (far && !far->isDead()) {
        shootMissileAt(far);
        return;
    }

    setFacingRight(!m_facingRight);
}

void Mecha::throwBombAt(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !scene()) {
        return;
    }

    const bool targetOnRight = monster->centerPos().x() >= scenePos().x();
    setFacingRight(targetOnRight);

    SoundManager::playMechaSpawn();
    playBodyAnimation(QStringLiteral("Mecha_attack"), false);

    const QPointF start = scenePos() + QPointF(targetOnRight ? -30.0 : 30.0, 30.0);
    const QPointF end = monster->centerPos();

    MechaBomb *bomb = new MechaBomb();
    bomb->setBezierPath(start, end, kMechaBombFlightMs);
    bomb->setZValue(pos().y() / 10.0 + 95.0);
    scene()->addItem(bomb);
    bomb->shoot();
}

void Mecha::shootMissileAt(BaseMonster *monster)
{
    if (!monster || monster->isDead() || !scene()) {
        return;
    }

    setFacingRight(monster->centerPos().x() >= scenePos().x());
    playBodyAnimation(QStringLiteral("Mecha_shoot"), false);

    Missile *missile = new Missile();
    const QPointF start = scenePos() + QPointF(m_facingRight ? 34.0 : -34.0, -12.0);
    const QPointF end = monster->centerPos();
    missile->setFixedPath(monster, start, end, kMechaMissileFlightMs);
    missile->setZValue(pos().y() / 10.0 + 100.0);
    scene()->addItem(missile);
    missile->shoot();
}

void Mecha::dropOil()
{
    if (!scene()) {
        return;
    }

    m_canDropOil = false;
    SoundManager::playMechaOil();

    playBodyAnimation(QStringLiteral("Mecha_shit"), false);
    playOilAnimation();

    MechaOil *oil = new MechaOil();
    oil->setPos(scenePos() + QPointF(0.0, 28.0));
    oil->setZValue(oil->pos().y() / 10.0 + 60.0);
    scene()->addItem(oil);
    oil->shoot();

    m_oilCooldownTimer.start(kMechaOilCooldownMs);
}

BaseMonster *Mecha::nearestGroundMonster(int *nearbyCount) const
{
    BaseMonster *nearest = nullptr;
    qreal nearestDistance = kMechaAttackRadius;
    int count = 0;

    const QPointF center = scenePos();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
            continue;
        }

        const qreal distance = QLineF(center, monster->centerPos()).length();
        if (distance <= kMechaAttackRadius) {
            ++count;

            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = monster;
            }
        }
    }

    if (nearbyCount) {
        *nearbyCount = count;
    }

    return nearest;
}

BaseMonster *Mecha::farMonster() const
{
    BaseMonster *candidate = nullptr;
    qreal nearestOutsideDistance = std::numeric_limits<qreal>::max();

    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        const qreal distance = QLineF(m_towerSceneCenter, monster->centerPos()).length();
        if (distance > kMechaAttackRadius && distance < nearestOutsideDistance) {
            nearestOutsideDistance = distance;
            candidate = monster;
        }
    }

    return candidate;
}

void Mecha::startActionTimer()
{
    if (!m_paused && !m_actionTimer.isActive()) {
        m_actionTimer.start(kMechaActionIntervalMs);
    }
}

void Mecha::stopActionTimer()
{
    m_actionTimer.stop();
}

void Mecha::beginMove(const QPointF &scenePoint)
{
    if (!scene()) {
        return;
    }

    m_destination = scenePoint;
    setFacingRight(m_destination.x() >= scenePos().x());

    stopActionTimer();
    m_moving = true;
    playBodyAnimation(QStringLiteral("Mecha_walk"), true);
    SoundManager::playMechaWalk();

    if (!m_paused) {
        m_moveTimer.start(16);
    }
}

void Mecha::moveStep()
{
    if (m_paused || !m_moving) {
        return;
    }

    const QPointF current = scenePos();
    QLineF line(current, m_destination);

    if (line.length() <= 4.0) {
        setPos(m_destination);
        updateSceneZ();
        m_moveTimer.stop();
        m_moving = false;
        playBodyAnimation(QStringLiteral("Mecha_walk"), true);
        startActionTimer();
        return;
    }

    const qreal distance = line.length();
    const qreal step = kMechaMoveSpeed * 0.016;
    const QPointF delta = m_destination - current;

    setPos(current.x() + delta.x() / distance * step,
           current.y() + delta.y() / distance * step);

    updateSceneZ();
}

void Mecha::updateSceneZ()
{
    setZValue(scenePos().y() / 10.0 + 70.0);
}

void Mecha::playBodyAnimation(const QString &animationName,
                              bool loop,
                              const QString &idleFrameName)
{
    stopBodyAnimation();

    const AnimationClip *clip = AnimationManager::instance()->animation(animationName);
    if (!clip || !clip->isValid()) {
        applyBodyFrame(frameOrFallback(idleFrameName,
                                       QSize(86, 86),
                                       QColor(95, 115, 120),
                                       QStringLiteral("ME")));
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    QTimer *timer = new QTimer(this);
    timer->setInterval(clip->intervalMs);
    m_bodyAnimationTimer = timer;

    const std::shared_ptr<int> frameIndex = std::make_shared<int>(0);
    applyBodyFrame(frames.first());

    QObject::connect(timer, &QTimer::timeout,
                     this,
                     [this, frames, frameIndex, timer, loop, idleFrameName]() mutable {
                         ++(*frameIndex);

                         if (*frameIndex >= frames.size()) {
                             if (loop) {
                                 *frameIndex = 0;
                             } else {
                                 applyBodyFrame(frameOrFallback(idleFrameName,
                                                                QSize(86, 86),
                                                                QColor(95, 115, 120),
                                                                QStringLiteral("ME")));
                                 timer->stop();
                                 timer->deleteLater();
                                 if (m_bodyAnimationTimer == timer) {
                                     m_bodyAnimationTimer = nullptr;
                                 }
                                 return;
                             }
                         }

                         applyBodyFrame(frames.at(*frameIndex));
                     });

    if (!m_paused) {
        timer->start();
    }
}

void Mecha::playOilAnimation()
{
    if (!m_oilLayer) {
        return;
    }

    stopOilAnimation();

    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("Mecha_shitting"));
    if (!clip || !clip->isValid()) {
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    QTimer *timer = new QTimer(this);
    timer->setInterval(clip->intervalMs);
    m_oilAnimationTimer = timer;

    const std::shared_ptr<int> frameIndex = std::make_shared<int>(0);
    m_oilLayer->setVisible(true);
    applyOilFrame(frames.first());

    QObject::connect(timer, &QTimer::timeout,
                     this,
                     [this, frames, frameIndex, timer]() mutable {
                         ++(*frameIndex);

                         if (*frameIndex >= frames.size()) {
                             if (m_oilLayer) {
                                 m_oilLayer->setVisible(false);
                             }

                             timer->stop();
                             timer->deleteLater();
                             if (m_oilAnimationTimer == timer) {
                                 m_oilAnimationTimer = nullptr;
                             }
                             return;
                         }

                         applyOilFrame(frames.at(*frameIndex));
                     });

    if (!m_paused) {
        timer->start();
    }
}

void Mecha::stopBodyAnimation()
{
    if (!m_bodyAnimationTimer) {
        return;
    }

    m_bodyAnimationTimer->stop();
    m_bodyAnimationTimer->deleteLater();
    m_bodyAnimationTimer = nullptr;
}

void Mecha::stopOilAnimation()
{
    if (!m_oilAnimationTimer) {
        return;
    }

    m_oilAnimationTimer->stop();
    m_oilAnimationTimer->deleteLater();
    m_oilAnimationTimer = nullptr;
}

void Mecha::applyBodyFrame(const QPixmap &pixmap)
{
    if (!m_body || pixmap.isNull()) {
        return;
    }

    QPixmap frame = pixmap;
    if (!m_facingRight) {
        frame = pixmap.transformed(QTransform().scale(-1.0, 1.0),
                                   Qt::SmoothTransformation);
    }

    m_body->setPixmap(frame);
    m_body->setOffset(-frame.width() / 2.0,
                      -frame.height() / 2.0);
}

void Mecha::applyOilFrame(const QPixmap &pixmap)
{
    if (!m_oilLayer || pixmap.isNull()) {
        return;
    }

    QPixmap frame = pixmap;
    if (!m_facingRight) {
        frame = pixmap.transformed(QTransform().scale(-1.0, 1.0),
                                   Qt::SmoothTransformation);
    }

    m_oilLayer->setPixmap(frame);
    m_oilLayer->setOffset(-frame.width() / 2.0,
                          -frame.height() / 2.0);
}

QPixmap Mecha::frameOrFallback(const QString &frameName,
                               const QSize &size,
                               const QColor &color,
                               const QString &label) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return fallbackPixmap(size, color, label);
}

QPixmap Mecha::fallbackPixmap(const QSize &size,
                              const QColor &color,
                              const QString &label) const
{
    QPixmap pixmap(size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(color));
    painter.setPen(QPen(QColor(45, 55, 60), 3));
    painter.drawRoundedRect(QRectF(10, 12, size.width() - 20, size.height() - 24), 10, 10);
    painter.setPen(QPen(Qt::white, 2));
    painter.drawText(QRectF(0, 0, size.width(), size.height()),
                     Qt::AlignCenter,
                     label);

    return pixmap;
}

void Mecha::setFacingRight(bool facingRight)
{
    if (m_facingRight == facingRight) {
        return;
    }

    m_facingRight = facingRight;

    if (m_body) {
        applyBodyFrame(m_body->pixmap());
    }
    if (m_oilLayer && !m_oilLayer->pixmap().isNull()) {
        applyOilFrame(m_oilLayer->pixmap());
    }
}
