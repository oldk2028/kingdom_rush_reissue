#include "Bullet/Twister.h"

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
#include <QtGlobal>

namespace
{
constexpr int kTwisterLifeMs = 5000;
constexpr int kTwisterHitIntervalMs = 500;
constexpr int kTwisterMoveIntervalMs = 1000;
constexpr int kTwisterMoveDurationMs = 1000;
constexpr qreal kTwisterSearchRadius = 500.0;
}

Twister::Twister(QGraphicsItem *parent)
    : Bullet(parent),
      m_frameIndex(0),
      m_frameIntervalMs(40),
      m_loopAnimation(false),
      m_phase(Phase::None),
      m_animationTimerWasActiveBeforePause(false),
      m_hitTimerWasActiveBeforePause(false),
      m_chaseTimerWasActiveBeforePause(false),
      m_lifeTimerWasActiveBeforePause(false),
      m_lifeRemainingMs(0),
      m_moveDurationMs(kTwisterMoveDurationMs),
      m_moving(false),
      m_movePausedAccumulatedMs(0),
      m_movePauseStartedMs(-1)
{
    m_createFrames = animationFrames(QStringLiteral("ArchMageTwister_create"),
                                     QStringLiteral("ArchMageTwister_0001.png"),
                                     QSize(90, 100),
                                     QColor(150, 140, 230, 170),
                                     QStringLiteral("TW"));
    m_twistFrames = animationFrames(QStringLiteral("ArchMageTwister_twist"),
                                    QStringLiteral("ArchMageTwister_0009.png"),
                                    QSize(92, 104),
                                    QColor(130, 130, 220, 170),
                                    QStringLiteral("TW"));
    m_endFrames = animationFrames(QStringLiteral("ArchMageTwister_end"),
                                  QStringLiteral("ArchMageTwister_0016.png"),
                                  QSize(90, 100),
                                  QColor(120, 120, 200, 120),
                                  QStringLiteral("TW"));

    setPixmap(m_createFrames.isEmpty() ? fallbackPixmap(QSize(90, 100),
                                                        QColor(150, 140, 230, 170),
                                                        QStringLiteral("TW"))
                                       : m_createFrames.first());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setZValue(250);

    connect(&m_animationTimer, &QTimer::timeout,
            this, &Twister::advanceAnimationFrame);
    connect(&m_hitTimer, &QTimer::timeout,
            this, &Twister::hitMonsters);
    connect(&m_chaseTimer, &QTimer::timeout,
            this, &Twister::beginMoveTowardNearestMonster);

    m_lifeTimer.setSingleShot(true);
    connect(&m_lifeTimer, &QTimer::timeout,
            this, &Twister::beginEnd);
}

void Twister::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    m_phase = Phase::Create;
    startAnimation(m_createFrames, false);
    m_lifeRemainingMs = kTwisterLifeMs;
    m_lifeTimer.start(kTwisterLifeMs);
}

void Twister::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    if (paused) {
        m_animationTimerWasActiveBeforePause = m_animationTimer.isActive();
        m_hitTimerWasActiveBeforePause = m_hitTimer.isActive();
        m_chaseTimerWasActiveBeforePause = m_chaseTimer.isActive();
        m_lifeTimerWasActiveBeforePause = m_lifeTimer.isActive();

        if (m_lifeTimerWasActiveBeforePause) {
            m_lifeRemainingMs = qMax(1, m_lifeTimer.remainingTime());
        }

        m_animationTimer.stop();
        m_hitTimer.stop();
        m_chaseTimer.stop();
        m_lifeTimer.stop();

        if (m_moveElapsedTimer.isValid()) {
            m_movePauseStartedMs = m_moveElapsedTimer.elapsed();
        }

        Bullet::setPaused(true);
        return;
    }

    if (m_moveElapsedTimer.isValid() && m_movePauseStartedMs >= 0) {
        m_movePausedAccumulatedMs += m_moveElapsedTimer.elapsed() - m_movePauseStartedMs;
        m_movePauseStartedMs = -1;
    }

    Bullet::setPaused(false);

    if (m_animationTimerWasActiveBeforePause) {
        m_animationTimer.start(m_frameIntervalMs);
    }
    if (m_hitTimerWasActiveBeforePause && m_phase == Phase::Twist) {
        m_hitTimer.start(kTwisterHitIntervalMs);
    }
    if (m_chaseTimerWasActiveBeforePause && m_phase == Phase::Twist) {
        m_chaseTimer.start(kTwisterMoveIntervalMs);
    }
    if (m_lifeTimerWasActiveBeforePause &&
        m_lifeRemainingMs > 0 &&
        m_phase != Phase::End) {
        m_lifeTimer.start(m_lifeRemainingMs);
    }
}

void Twister::moveStep()
{
    if (m_paused || m_removing || !m_moving) {
        return;
    }

    const qreal t = qBound<qreal>(
        0.0,
        static_cast<qreal>(m_moveElapsedTimer.elapsed() - m_movePausedAccumulatedMs) /
            static_cast<qreal>(m_moveDurationMs),
        1.0);

    setPos(m_moveStartPoint + (m_moveEndPoint - m_moveStartPoint) * t);

    if (t >= 1.0) {
        m_moveTimer.stop();
        m_moving = false;
    }
}

void Twister::advanceAnimationFrame()
{
    if (m_paused || m_removing || m_currentFrames.isEmpty()) {
        return;
    }

    ++m_frameIndex;

    if (m_frameIndex >= m_currentFrames.size()) {
        if (m_loopAnimation) {
            m_frameIndex = 0;
        } else {
            m_animationTimer.stop();

            if (m_phase == Phase::Create) {
                beginTwist();
            } else if (m_phase == Phase::End) {
                removeBullet();
            }
            return;
        }
    }

    const QPixmap frame = m_currentFrames.at(m_frameIndex);
    setPixmap(frame);
    setOffset(-frame.width() / 2.0, -frame.height() / 2.0);
}

void Twister::beginTwist()
{
    if (m_removing) {
        return;
    }

    m_phase = Phase::Twist;
    SoundManager::playArchmageTwister();

    startAnimation(m_twistFrames, true);
    hitMonsters();
    beginMoveTowardNearestMonster();

    m_hitTimer.start(kTwisterHitIntervalMs);
    m_chaseTimer.start(kTwisterMoveIntervalMs);
}

void Twister::beginEnd()
{
    if (m_removing || m_phase == Phase::End) {
        return;
    }

    m_phase = Phase::End;
    m_hitTimer.stop();
    m_chaseTimer.stop();
    m_moveTimer.stop();
    m_moving = false;

    startAnimation(m_endFrames, false);
}

void Twister::hitMonsters()
{
    if (m_paused || m_removing || m_phase != Phase::Twist) {
        return;
    }

    const QRectF twisterRect = sceneBoundingRect().adjusted(-8.0, -8.0, 8.0, 8.0);
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        if (twisterRect.intersects(monster->sceneBoundingRect())) {

            monster->takeDirectDamage(maxForce());
        }
    }
}

void Twister::beginMoveTowardNearestMonster()
{
    if (m_paused || m_removing || m_phase != Phase::Twist) {
        return;
    }

    BaseMonster *monster = findNearestMonster();
    if (!monster) {
        return;
    }

    m_moveStartPoint = scenePos();
    m_moveEndPoint = monster->centerPos();
    m_moveDurationMs = kTwisterMoveDurationMs;
    m_movePausedAccumulatedMs = 0;
    m_movePauseStartedMs = -1;
    m_moveElapsedTimer.restart();
    m_moving = true;

    if (!m_moveTimer.isActive()) {
        m_moveTimer.start(16);
    }
}

BaseMonster *Twister::findNearestMonster() const
{
    BaseMonster *nearestMonster = nullptr;
    qreal nearestDistance = kTwisterSearchRadius;

    const QPointF center = scenePos();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        const qreal distance = QLineF(center, monster->centerPos()).length();
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestMonster = monster;
        }
    }

    return nearestMonster;
}

QVector<QPixmap> Twister::animationFrames(const QString &name,
                                          const QString &fallbackFrameName,
                                          const QSize &fallbackSize,
                                          const QColor &fallbackColor,
                                          const QString &fallbackLabel) const
{
    const AnimationClip *clip = AnimationManager::instance()->animation(name);
    if (clip && clip->isValid()) {
        return clip->frames;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (cache->contains(fallbackFrameName)) {
        const QPixmap frame = cache->frame(fallbackFrameName);
        if (!frame.isNull()) {
            return QVector<QPixmap>{frame};
        }
    }

    return QVector<QPixmap>{fallbackPixmap(fallbackSize, fallbackColor, fallbackLabel)};
}

void Twister::startAnimation(const QVector<QPixmap> &frames, bool loop)
{
    if (frames.isEmpty()) {
        return;
    }

    m_animationTimer.stop();
    m_currentFrames = frames;
    m_loopAnimation = loop;
    m_frameIndex = 0;

    const QPixmap frame = m_currentFrames.first();
    setPixmap(frame);
    setOffset(-frame.width() / 2.0, -frame.height() / 2.0);

    if (!m_paused) {
        m_animationTimer.start(m_frameIntervalMs);
    }
}

QPixmap Twister::fallbackPixmap(const QSize &size,
                                const QColor &color,
                                const QString &label) const
{
    QPixmap pixmap(size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(color));
    painter.setPen(QPen(QColor(90, 80, 160), 3));
    painter.drawEllipse(QRectF(10, 10, size.width() - 20, size.height() - 20));
    painter.setPen(QPen(Qt::white, 2));
    painter.drawText(QRectF(0, 0, size.width(), size.height()), Qt::AlignCenter, label);

    return pixmap;
}
