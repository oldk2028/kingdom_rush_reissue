#include "Soldier/BaseSoldier.h"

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
#include <QRectF>
#include <QTransform>
#include <QtMath>

namespace
{
constexpr qreal kSoldierSpeed = 100.0;
constexpr qreal kEngageRadius = 50.0;
constexpr qreal kMonsterSideOffset = 24.0;
constexpr int kMoveIntervalMs = 16;
constexpr int kLookIntervalMs = 1000;
}

BaseSoldier::BaseSoldier(QGraphicsItem *parent)
    : QObject(),
      QGraphicsPixmapItem(parent),
      m_level(1),
      m_force(3),
      m_maxHp(50),
      m_currentHp(50),
      m_state(SoldierState::None),
      m_lastAnimatedState(SoldierState::None),
      m_homeLocation(0.0, 0.0),
      m_destination(0.0, 0.0),
      m_speed(kSoldierSpeed),
      m_attackWhenArrived(false),
      m_paused(false),
      m_moveTimerWasActiveBeforePause(false),
      m_lookTimerWasActiveBeforePause(false),
      m_attackTimerWasActiveBeforePause(false),
      m_animationTimerWasActiveBeforePause(false),
      m_isCountingFightSound(false),
      m_nearestMonster(nullptr),
      m_animationTimer(nullptr),
      m_healthBarBg(nullptr),
      m_healthBarFill(nullptr)
{
    setAcceptedMouseButtons(Qt::NoButton);
    setTransformationMode(Qt::SmoothTransformation);

    connect(&m_moveTimer, &QTimer::timeout,
            this, &BaseSoldier::advanceToDestination);
    connect(&m_lookForMonsterTimer, &QTimer::timeout,
            this, &BaseSoldier::lookingForMonsters);
    connect(&m_attackTimer, &QTimer::timeout,
            this, &BaseSoldier::attackTick);
}

BaseSoldier::~BaseSoldier()
{
    releaseBlockedMonster();
    m_moveTimer.stop();
    m_lookForMonsterTimer.stop();
    m_attackTimer.stop();
    stopAnimation();
    endFightSound();
}

void BaseSoldier::setSoldierStats(int level, int force, int maxHp)
{
    m_level = qMax(1, level);
    m_force = qMax(1, force);
    m_maxHp = qMax(1, maxHp);
    m_currentHp = m_maxHp;
    updateHealthBar();
}

void BaseSoldier::setupSoldierVisual(const QPixmap &pixmap)
{
    if (!pixmap.isNull()) {
        applyFrame(pixmap);
    } else {
        applyFrame(createFallbackSoldierPixmap());
    }

    createHealthBar();
    updateHealthBar();
}

void BaseSoldier::runToLocation(const QPointF &localPoint)
{
    if (isDead()) {
        return;
    }

    releaseBlockedMonster();
    m_attackTimer.stop();
    m_homeLocation = localPoint;
    moveToLocalDestination(localPoint, false);
}

void BaseSoldier::removeSoldier()
{
    stopSoldierActivity();

    setParentItem(nullptr);

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}

void BaseSoldier::stopSoldierActivity()
{
    releaseBlockedMonster();
    m_moveTimer.stop();
    m_lookForMonsterTimer.stop();
    m_attackTimer.stop();
    stopAnimation();
    endFightSound();
    m_attackWhenArrived = false;
}

bool BaseSoldier::isDead() const
{
    return m_state == SoldierState::Death || m_currentHp <= 0;
}

bool BaseSoldier::isWaiting() const
{
    return m_state == SoldierState::Wait;
}

int BaseSoldier::level() const
{
    return m_level;
}

int BaseSoldier::force() const
{
    return m_force;
}

int BaseSoldier::maxHp() const
{
    return m_maxHp;
}

int BaseSoldier::currentHp() const
{
    return m_currentHp;
}

QPointF BaseSoldier::homeLocation() const
{
    return m_homeLocation;
}

void BaseSoldier::healToFull()
{
    if (isDead()) {
        return;
    }

    m_currentHp = m_maxHp;
    updateHealthBar();
}

void BaseSoldier::releaseBlockedMonster()
{
    endFightSound();

    if (m_nearestMonster && !m_nearestMonster->isDead()) {
        m_nearestMonster->setBlockedBySoldier(false);
        m_nearestMonster->restartWalking();
    }

    m_nearestMonster = nullptr;
}

void BaseSoldier::setPaused(bool paused)
{
    if (m_paused == paused || isDead()) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_moveTimerWasActiveBeforePause = m_moveTimer.isActive();
        m_lookTimerWasActiveBeforePause = m_lookForMonsterTimer.isActive();
        m_attackTimerWasActiveBeforePause = m_attackTimer.isActive();
        m_animationTimerWasActiveBeforePause = m_animationTimer && m_animationTimer->isActive();

        m_moveTimer.stop();
        m_lookForMonsterTimer.stop();
        m_attackTimer.stop();
        if (m_animationTimer) {
            m_animationTimer->stop();
        }
        endFightSound();
        return;
    }

    if (m_animationTimerWasActiveBeforePause && m_animationTimer) {
        m_animationTimer->start();
    }
    if (m_moveTimerWasActiveBeforePause) {
        m_moveTimer.start(kMoveIntervalMs);
    }
    if (m_lookTimerWasActiveBeforePause) {
        m_lookForMonsterTimer.start(kLookIntervalMs);
    }
    if (m_attackTimerWasActiveBeforePause && m_state == SoldierState::Hit) {
        m_attackTimer.start(attackIntervalMs());
        beginFightSound();
    }
}

bool BaseSoldier::isPaused() const
{
    return m_paused;
}

void BaseSoldier::beginFightSound()
{
    if (m_isCountingFightSound || m_paused || isDead()) {
        return;
    }

    m_isCountingFightSound = true;
    SoundManager::beginSoldierFight();
}

void BaseSoldier::endFightSound()
{
    if (!m_isCountingFightSound) {
        return;
    }

    m_isCountingFightSound = false;
    SoundManager::endSoldierFight();
}

QString BaseSoldier::idleFrameName() const
{
    return QString("soldier_lvl%1_0001.png").arg(m_level);
}

QString BaseSoldier::runAnimationName() const
{
    return QString("level%1_barracksSoilder_run").arg(m_level);
}

QString BaseSoldier::attackAnimationName() const
{
    return QString("level%1_barracksSoilder_attack").arg(m_level);
}

QString BaseSoldier::deathAnimationName() const
{
    return QString("level%1_barracksSoilder_dead").arg(m_level);
}

bool BaseSoldier::removeAfterDeath() const
{
    return false;
}

int BaseSoldier::attackIntervalMs() const
{
    return 1000;
}

BaseSoldier::AttackProfile BaseSoldier::nextAttackProfile()
{
    AttackProfile profile;
    profile.damage = m_force;
    return profile;
}

void BaseSoldier::attackMonster()
{
    if (!m_nearestMonster || m_nearestMonster->isDead()) {
        m_attackTimer.stop();
        endFightSound();
        returnHome();
        return;
    }

    m_nearestMonster->startAttackingSoldierAt(scenePos());
    beginFightSound();

    const AttackProfile profile = nextAttackProfile();

    if (!profile.animationName.isEmpty()) {
        playAnimation(profile.animationName, true);
    }

    const int monsterForce = m_nearestMonster->force();

    if (profile.healToFull) {
        m_currentHp = m_maxHp;
    } else {
        if (profile.damage > 0) {
            if (profile.directDamage) {
                m_nearestMonster->takeDirectDamage(profile.damage);
            } else {
                m_nearestMonster->takeDamage(profile.damage);
            }
        }

        if (profile.goldReward > 0) {
            GameManager::instance()->addGold(profile.goldReward);
        }

        if (profile.takeCounterDamage) {
            m_currentHp -= monsterForce;
            if (m_currentHp < 0) {
                m_currentHp = 0;
            }
        }
    }

    const bool monsterDiedThisTick = (!m_nearestMonster || m_nearestMonster->isDead());

    updateHealthBar();

    if (m_currentHp == 0) {
        die();
        return;
    }

    if (monsterDiedThisTick) {
        m_attackTimer.stop();
        endFightSound();
        m_nearestMonster = nullptr;
        returnHome();
    }
}

void BaseSoldier::advanceToDestination()
{
    if (m_paused) {
        return;
    }

    if (isDead()) {
        m_moveTimer.stop();
        return;
    }

    const QPointF current = pos();
    QLineF line(current, m_destination);
    const qreal distance = line.length();

    if (distance <= 0.001) {
        m_moveTimer.stop();
        setPos(m_destination);

        if (m_attackWhenArrived) {
            setState(SoldierState::Hit);
            beginFightSound();
            m_attackTimer.start(attackIntervalMs());
            attackTick();
        } else {
            setState(SoldierState::Wait);
            m_lookForMonsterTimer.start(kLookIntervalMs);
        }

        return;
    }

    const qreal step = m_speed * (kMoveIntervalMs / 1000.0);

    if (distance <= step) {
        setPos(m_destination);
        return;
    }

    const qreal dx = m_destination.x() - current.x();
    const qreal dy = m_destination.y() - current.y();

    setPos(current.x() + dx / distance * step,
           current.y() + dy / distance * step);
}

void BaseSoldier::lookingForMonsters()
{
    if (m_paused || isDead() || m_state != SoldierState::Wait) {
        return;
    }

    const auto monsters = GameManager::instance()->monsters();
    BaseMonster *nearest = nullptr;
    qreal nearestDistance = kEngageRadius;
    const QPointF soldierScenePos = scenePos();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead()) {
            continue;
        }

        if (!monster->canBeBlockedBySoldier() || monster->isBlockedBySoldier()) {
            continue;
        }

        const qreal distance = QLineF(soldierScenePos,
                                      monster->centerPos()).length();

        if (distance <= kEngageRadius && distance < nearestDistance) {
            nearestDistance = distance;
            nearest = monster;
        }
    }

    if (!nearest) {
        checkDirection(m_homeLocation.x() >= x()
                           ? QPointF(x() + 1.0, y())
                           : QPointF(x() - 1.0, y()));
        return;
    }

    m_nearestMonster = nearest;
    m_nearestMonster->stopWalking();
    m_nearestMonster->setBlockedBySoldier(true);

    m_lookForMonsterTimer.stop();
    runToMonster();
}

void BaseSoldier::attackTick()
{
    if (m_paused) {
        return;
    }

    if (isDead()) {
        m_attackTimer.stop();
        return;
    }

    attackMonster();
}

void BaseSoldier::createHealthBar()
{
    if (m_healthBarBg) {
        return;
    }

    m_healthBarBg = new QGraphicsRectItem(this);



    m_healthBarBg->setPos(-16, -34);
    m_healthBarBg->setRect(0, 0, 32, 5);
    m_healthBarBg->setBrush(QBrush(QColor(65, 20, 20)));
    m_healthBarBg->setPen(QPen(Qt::NoPen));
    m_healthBarBg->setZValue(10);

    m_healthBarFill = new QGraphicsRectItem(m_healthBarBg);
    m_healthBarFill->setRect(1, 1, 30, 3);
    m_healthBarFill->setBrush(QBrush(QColor(45, 210, 75)));
    m_healthBarFill->setPen(QPen(Qt::NoPen));
    m_healthBarFill->setZValue(11);
}

void BaseSoldier::updateHealthBar()
{
    if (!m_healthBarFill || m_maxHp <= 0) {
        return;
    }

    const qreal ratio = qBound<qreal>(0.0,
                                      static_cast<qreal>(m_currentHp) / m_maxHp,
                                      1.0);
    m_healthBarFill->setRect(1, 1, 30 * ratio, 3);

    if (m_healthBarBg) {
        m_healthBarBg->setVisible(!isDead());
    }
}

void BaseSoldier::setState(SoldierState state)
{
    if (m_state == state) {
        return;
    }

    m_state = state;

    if (m_lastAnimatedState == state) {
        return;
    }

    m_lastAnimatedState = state;

    switch (m_state) {
    case SoldierState::Run:
        playAnimation(runAnimationName(), true);
        break;
    case SoldierState::Hit:
        playAnimation(attackAnimationName(), true);
        break;
    case SoldierState::Wait:
        stopAnimation();
        resetToIdleFrame();
        break;
    case SoldierState::Death:
        playAnimation(deathAnimationName(), false);
        break;
    case SoldierState::None:
    default:
        break;
    }
}

void BaseSoldier::moveToLocalDestination(const QPointF &destination,
                                         bool attackWhenArrived)
{
    m_moveTimer.stop();
    m_lookForMonsterTimer.stop();
    m_attackTimer.stop();
    if (!attackWhenArrived) {
        endFightSound();
    }

    m_destination = destination;
    m_attackWhenArrived = attackWhenArrived;

    checkDirection(destination);
    setState(SoldierState::Run);
    if (!m_paused) {
        m_moveTimer.start(kMoveIntervalMs);
    }
}

void BaseSoldier::runToMonster()
{
    if (!m_nearestMonster || m_nearestMonster->isDead()) {
        m_nearestMonster = nullptr;
        returnHome();
        return;
    }

    const QPointF monsterScenePos = m_nearestMonster->centerPos();
    const QPointF soldierScenePos = scenePos();
    const qreal sideOffset = (monsterScenePos.x() >= soldierScenePos.x())
                                 ? -kMonsterSideOffset
                                 : kMonsterSideOffset;

    QPointF targetScenePos = monsterScenePos + QPointF(sideOffset, 14.0);
    const QPointF localDestination = localPointFromScene(targetScenePos);

    moveToLocalDestination(localDestination, true);
}

void BaseSoldier::returnHome()
{
    releaseBlockedMonster();
    moveToLocalDestination(m_homeLocation, false);
}

void BaseSoldier::die()
{
    if (m_state == SoldierState::Death) {
        return;
    }

    releaseBlockedMonster();
    endFightSound();

    m_moveTimer.stop();
    m_lookForMonsterTimer.stop();
    m_attackTimer.stop();

    setState(SoldierState::Death);
    updateHealthBar();

    QTimer::singleShot(900, this, [this]() {
        if (m_state != SoldierState::Death) {
            return;
        }

        if (removeAfterDeath()) {
            removeSoldier();
        } else {
            setVisible(false);
        }
    });
}

void BaseSoldier::checkDirection(const QPointF &localPoint)
{
    if (localPoint.x() < x()) {
        setTransform(QTransform::fromScale(-1.0, 1.0), false);
    } else {
        setTransform(QTransform(), false);
    }
}

bool BaseSoldier::monsterIsOnLeft() const
{
    return m_nearestMonster && m_nearestMonster->centerPos().x() < scenePos().x();
}

QPointF BaseSoldier::localPointFromScene(const QPointF &scenePoint) const
{
    if (parentItem()) {
        return parentItem()->mapFromScene(scenePoint);
    }

    return scenePoint;
}

void BaseSoldier::playAnimation(const QString &animationName, bool loop)
{
    stopAnimation();

    const AnimationClip *clip = AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        if (animationName == deathAnimationName()) {
            setOpacity(0.55);
        } else {
            resetToIdleFrame();
        }
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    m_animationTimer = timer;

    int *frameIndex = new int(0);
    applyFrame(frames.at(*frameIndex));

    connect(timer, &QTimer::timeout,
            this,
            [this, frames, frameIndex, timer, loop]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    if (loop) {
                        *frameIndex = 0;
                    } else {
                        if (m_animationTimer == timer) {
                            m_animationTimer = nullptr;
                        }

                        timer->stop();
                        timer->deleteLater();
                        delete frameIndex;
                        return;
                    }
                }

                applyFrame(frames.at(*frameIndex));
            });

    if (!m_paused) {
        timer->start();
    }
}

void BaseSoldier::resetToIdleFrame()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    const QString frameName = idleFrameName();

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            applyFrame(pixmap);
            return;
        }
    }

    applyFrame(createFallbackSoldierPixmap());
}

void BaseSoldier::stopAnimation()
{
    if (!m_animationTimer) {
        return;
    }

    m_animationTimer->stop();
    m_animationTimer->deleteLater();
    m_animationTimer = nullptr;
}

void BaseSoldier::applyFrame(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
}

QPixmap BaseSoldier::createFallbackSoldierPixmap() const
{
    QPixmap pixmap(30, 42);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(92, 122, 72)));
    painter.setPen(QPen(QColor(42, 61, 36), 2));
    painter.drawRoundedRect(QRectF(8, 18, 14, 18), 4, 4);

    painter.setBrush(QBrush(QColor(224, 184, 128)));
    painter.drawEllipse(QRectF(8, 6, 14, 14));

    painter.setPen(QPen(QColor(88, 74, 52), 3));
    painter.drawLine(QPointF(23, 18), QPointF(28, 10));

    painter.setPen(QPen(QColor(45, 35, 25), 2));
    painter.drawLine(QPointF(11, 35), QPointF(8, 41));
    painter.drawLine(QPointF(19, 35), QPointF(22, 41));

    return pixmap;
}
