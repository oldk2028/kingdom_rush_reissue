#include "BaseMonster.h"

#include "Data/AnimationManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QLineF>
#include <QPainter>
#include <QPen>
#include <QTransform>
#include <QtMath>

BaseMonster::BaseMonster(const QVector<QPointF> &path, QGraphicsItem *parent)
    : QObject(),
      QGraphicsPixmapItem(parent),
      m_path(path),
      m_targetIndex(1),
      m_speed(40.0),
      m_maxHp(1),
      m_currentHp(1),
      m_rewardGold(0),
      m_force(8),
      m_armor(0),
      m_monsterType(MonsterType::Thug),
      m_blockedBySoldier(false),
      m_canBeBlockedBySoldier(true),
      m_canBeTargetedByTower(true),
      m_paused(false),
      m_moveTimerWasActiveBeforePause(false),
      m_animationTimerWasActiveBeforePause(false),
      m_slowed(false),
      m_slowOriginalSpeed(40.0),
      m_slowRemainingMs(0),
      m_temporaryArmorBonus(0),
      m_armorBonusRemainingMs(0),
      m_healthBarColor(40, 210, 70),
      m_dead(false),
      m_state(MonsterState::None),
      m_animationFrameIndex(0),
      m_animationLoops(false),
      m_removeAfterAnimation(false),
      m_animationFlipHorizontally(false),
      m_resumeWalkingAfterAnimation(false),
      m_introCombatLocked(false),
      m_introPreviousCanBeBlockedBySoldier(true),
      m_introPreviousCanBeTargetedByTower(true),
      m_healthBarBg(nullptr),
      m_healthBarFill(nullptr)
{
    connect(&m_moveTimer, &QTimer::timeout, this, &BaseMonster::advanceAlongPath);
    connect(&m_animationTimer, &QTimer::timeout,
            this, &BaseMonster::advanceMonsterAnimationFrame);
    m_slowTimer.setSingleShot(true);
    connect(&m_slowTimer, &QTimer::timeout,
            this, &BaseMonster::finishSlowEffect);

    m_armorBonusTimer.setSingleShot(true);
    connect(&m_armorBonusTimer, &QTimer::timeout,
            this, &BaseMonster::finishArmorBonusEffect);
}

BaseMonster::~BaseMonster()
{
    m_moveTimer.stop();
    m_animationTimer.stop();
    m_slowTimer.stop();
    m_armorBonusTimer.stop();
}

void BaseMonster::setMonsterStats(int maxHp, qreal speed, int rewardGold, int force)
{
    m_maxHp = qMax(1, maxHp);
    m_currentHp = m_maxHp;
    m_speed = qMax<qreal>(1.0, speed);
    m_rewardGold = qMax(0, rewardGold);
    m_force = qMax(0, force);
    updateHealthBar();
}

void BaseMonster::setMonsterPixmap(const QPixmap &pixmap)
{
    applyMonsterFrame(pixmap, false);
    setTransformationMode(Qt::SmoothTransformation);

    const qreal healthBarY = -pixmap.height() / 2.0 - 8.0;

    if (!m_healthBarBg) {
        m_healthBarBg = new QGraphicsRectItem(this);
        m_healthBarBg->setRect(0, 0, 36, 5);
        m_healthBarBg->setBrush(QBrush(QColor(60, 20, 20)));
        m_healthBarBg->setPen(QPen(Qt::NoPen));
        m_healthBarBg->setZValue(10);
    }

    m_healthBarBg->setPos(-18, healthBarY);

    if (!m_healthBarFill) {
        m_healthBarFill = new QGraphicsRectItem(m_healthBarBg);
        m_healthBarFill->setRect(1, 1, 34, 3);
        m_healthBarFill->setPen(QPen(Qt::NoPen));
        m_healthBarFill->setZValue(11);
    }

    m_healthBarFill->setBrush(QBrush(m_healthBarColor));
    updateHealthBar();
}

void BaseMonster::setMonsterType(MonsterType type)
{
    m_monsterType = type;
}

void BaseMonster::setArmor(int armor)
{
    m_armor = qBound(0, armor, 95);
}

void BaseMonster::setCanBeBlockedBySoldier(bool canBeBlocked)
{
    m_canBeBlockedBySoldier = canBeBlocked;
    if (!m_canBeBlockedBySoldier) {
        m_blockedBySoldier = false;
    }
}

void BaseMonster::setCanBeTargetedByTower(bool canBeTargeted)
{
    m_canBeTargetedByTower = canBeTargeted;
}

void BaseMonster::setHealthBarColor(const QColor &color)
{
    m_healthBarColor = color;
    if (m_healthBarFill) {
        m_healthBarFill->setBrush(QBrush(m_healthBarColor));
    }
}

void BaseMonster::setHealthBarVisible(bool visible)
{
    if (m_healthBarBg) {
        m_healthBarBg->setVisible(visible);
    }
}

void BaseMonster::setIdleFrameName(const QString &frameName)
{
    m_idleFrameName = frameName;
}

QPixmap BaseMonster::monsterPixmapFromFrame(const QString &frameName,
                                            const QSize &fallbackSize,
                                            const QColor &fallbackColor) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (cache->contains(frameName)) {
        const QPixmap frame = cache->frame(frameName);
        if (!frame.isNull()) {
            return frame;
        }
    }

    QPixmap pixmap(fallbackSize);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(fallbackColor.darker(180), 2));
    painter.setBrush(QBrush(fallbackColor));
    painter.drawEllipse(QRectF(fallbackSize.width() * 0.28,
                               fallbackSize.height() * 0.08,
                               fallbackSize.width() * 0.44,
                               fallbackSize.height() * 0.30));
    painter.drawRoundedRect(QRectF(fallbackSize.width() * 0.22,
                                   fallbackSize.height() * 0.42,
                                   fallbackSize.width() * 0.56,
                                   fallbackSize.height() * 0.42),
                            5, 5);
    painter.setPen(QPen(fallbackColor.darker(220), 3));
    painter.drawLine(QPointF(fallbackSize.width() * 0.35, fallbackSize.height() * 0.82),
                     QPointF(fallbackSize.width() * 0.25, fallbackSize.height() * 0.98));
    painter.drawLine(QPointF(fallbackSize.width() * 0.65, fallbackSize.height() * 0.82),
                     QPointF(fallbackSize.width() * 0.75, fallbackSize.height() * 0.98));

    return pixmap;
}

void BaseMonster::startWalking()
{
    if (m_path.isEmpty()) {
        return;
    }

    setPos(m_path.first());
    setZValue(y() / 10.0);

    if (m_path.size() == 1) {
        finishAtGoal();
        return;
    }

    m_targetIndex = 1;
    if (!m_paused) {
        m_moveTimer.start(16);
    }
}

void BaseMonster::startWalkingWithIntro(const QString &animationName)
{
    startWalking();

    if (m_dead || m_path.size() <= 1) {
        return;
    }

    m_moveTimer.stop();
    m_state = MonsterState::None;
    beginIntroCombatLock();
    playMonsterAnimation(animationName, false, false);

    if (m_animationFrames.isEmpty()) {
        endIntroCombatLock();
        restartWalking();
        return;
    }

    m_resumeWalkingAfterAnimation = true;
}

void BaseMonster::stopWalking()
{
    if (m_dead) {
        return;
    }

    m_moveTimer.stop();
    stopMonsterAnimation();
}

void BaseMonster::restartWalking()
{
    if (m_dead || m_path.size() <= 1 || m_targetIndex >= m_path.size()) {
        return;
    }

    m_blockedBySoldier = false;

    const MonsterState walkState = walkingStateTowardTarget();
    m_state = MonsterState::None;
    setState(walkState);

    if (!m_paused && !m_moveTimer.isActive()) {
        m_moveTimer.start(16);
    }
}

void BaseMonster::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_moveTimerWasActiveBeforePause = m_moveTimer.isActive();
        m_animationTimerWasActiveBeforePause = m_animationTimer.isActive();
        m_moveTimer.stop();
        m_animationTimer.stop();
        if (m_slowTimer.isActive()) {
            m_slowRemainingMs = qMax(1, m_slowTimer.remainingTime());
            m_slowTimer.stop();
        }

        if (m_armorBonusTimer.isActive()) {
            m_armorBonusRemainingMs = qMax(1, m_armorBonusTimer.remainingTime());
            m_armorBonusTimer.stop();
        }

        onPauseChanged(true);
        return;
    }

    if (!m_animationFrames.isEmpty()) {
        m_animationTimer.start();
    }

    if (m_moveTimerWasActiveBeforePause && !m_blockedBySoldier) {
        m_moveTimer.start(16);
    }

    if (m_slowed && m_slowRemainingMs > 0 && !m_slowTimer.isActive()) {
        m_slowTimer.start(m_slowRemainingMs);
    }

    if (m_temporaryArmorBonus > 0 && m_armorBonusRemainingMs > 0 && !m_armorBonusTimer.isActive()) {
        m_armorBonusTimer.start(m_armorBonusRemainingMs);
    }

    onPauseChanged(false);
}

bool BaseMonster::isPaused() const
{
    return m_paused;
}

void BaseMonster::advanceAlongPath()
{
    if (m_paused || m_dead || m_targetIndex >= m_path.size()) {
        return;
    }

    QPointF current = pos();
    QPointF target = m_path[m_targetIndex];

    QLineF line(current, target);
    qreal distance = line.length();

    if (distance <= 0.001) {
        ++m_targetIndex;
        return;
    }

    qreal step = m_speed * 0.016;

    if (distance <= step) {
        setPos(target);
        setZValue(y() / 10.0);

        if (m_targetIndex == m_path.size() - 1) {
            finishAtGoal();
            return;
        }

        ++m_targetIndex;
        return;
    }

    qreal dx = target.x() - current.x();
    qreal dy = target.y() - current.y();
    QPointF next(current.x() + dx / distance * step,
                 current.y() + dy / distance * step);

    setPos(next);
    setZValue(y() / 10.0);

    if (qAbs(dx) >= qAbs(dy)) {
        setState(dx >= 0 ? MonsterState::WalkRight : MonsterState::WalkLeft);
    } else {
        setState(dy >= 0 ? MonsterState::WalkDown : MonsterState::WalkUp);
    }
}

void BaseMonster::takeDamage(int damage)
{
    if (m_dead || damage <= 0) {
        return;
    }

    const int actualDamage = qMax(1, qRound(damage * (100 - armor()) / 100.0));
    m_currentHp -= actualDamage;
    if (m_currentHp < 0) {
        m_currentHp = 0;
    }

    updateHealthBar();

    if (m_currentHp == 0) {
        die();
    }
}

void BaseMonster::takeDirectDamage(int damage)
{
    if (m_dead || damage <= 0) {
        return;
    }

    m_currentHp -= damage;
    if (m_currentHp < 0) {
        m_currentHp = 0;
    }

    updateHealthBar();

    if (m_currentHp == 0) {
        die();
    }
}

void BaseMonster::heal(int amount)
{
    if (m_dead || amount <= 0 || m_currentHp >= m_maxHp) {
        return;
    }

    m_currentHp = qMin(m_maxHp, m_currentHp + amount);
    updateHealthBar();
}

void BaseMonster::applySlow(int durationMs, qreal speedReduction)
{
    if (m_dead || durationMs <= 0 || speedReduction <= 0.0 || m_slowed) {
        return;
    }

    m_slowed = true;
    m_slowOriginalSpeed = m_speed;
    m_slowRemainingMs = durationMs;
    m_speed = qMax<qreal>(1.0, m_speed - speedReduction);

    if (!m_paused) {
        m_slowTimer.start(durationMs);
    }
}

void BaseMonster::finishSlowEffect()
{
    if (!m_slowed) {
        return;
    }

    m_speed = m_slowOriginalSpeed;
    m_slowed = false;
    m_slowRemainingMs = 0;
}

void BaseMonster::applyTemporaryArmorBonus(int bonusArmor, int durationMs)
{
    if (m_dead || bonusArmor <= 0 || durationMs <= 0) {
        return;
    }

    m_temporaryArmorBonus = qMax(m_temporaryArmorBonus, bonusArmor);
    m_armorBonusRemainingMs = durationMs;

    if (!m_paused) {
        m_armorBonusTimer.start(durationMs);
    }
}

void BaseMonster::finishArmorBonusEffect()
{
    m_temporaryArmorBonus = 0;
    m_armorBonusRemainingMs = 0;
}

bool BaseMonster::isDead() const
{
    return m_dead;
}

bool BaseMonster::isBlockedBySoldier() const
{
    return m_blockedBySoldier;
}

bool BaseMonster::canBeBlockedBySoldier() const
{
    return m_canBeBlockedBySoldier;
}

bool BaseMonster::canBeTargetedByTower() const
{
    return m_canBeTargetedByTower;
}

void BaseMonster::setBlockedBySoldier(bool blocked)
{
    m_blockedBySoldier = m_canBeBlockedBySoldier && blocked;

    if (!m_blockedBySoldier &&
        (m_state == MonsterState::AttackLeft || m_state == MonsterState::AttackRight)) {
        stopMonsterAnimation();
    }
}

void BaseMonster::startAttackingSoldierAt(const QPointF &soldierScenePos)
{
    if (m_paused || m_dead || !m_blockedBySoldier) {
        return;
    }

    m_moveTimer.stop();

    const MonsterState attackState = soldierScenePos.x() < centerPos().x()
                                         ? MonsterState::AttackLeft
                                         : MonsterState::AttackRight;
    setState(attackState);
}

int BaseMonster::force() const
{
    return m_force;
}

int BaseMonster::rewardGold() const
{
    return m_rewardGold;
}

int BaseMonster::armor() const
{
    return qBound(0, m_armor + m_temporaryArmorBonus, 95);
}

int BaseMonster::currentHp() const
{
    return m_currentHp;
}

int BaseMonster::maxHp() const
{
    return m_maxHp;
}

bool BaseMonster::isWounded() const
{
    return !m_dead && m_currentHp > 0 && m_currentHp < m_maxHp;
}

MonsterType BaseMonster::monsterType() const
{
    return m_monsterType;
}

QPointF BaseMonster::centerPos() const
{
    return sceneBoundingRect().center();
}

void BaseMonster::updateHealthBar()
{
    if (!m_healthBarFill || m_maxHp <= 0) {
        return;
    }

    qreal ratio = qBound<qreal>(0.0, static_cast<qreal>(m_currentHp) / m_maxHp, 1.0);
    m_healthBarFill->setRect(1, 1, 34 * ratio, 3);
}

void BaseMonster::die()
{
    if (m_dead) {
        return;
    }

    m_dead = true;
    m_blockedBySoldier = false;
    m_moveTimer.stop();

    if (m_healthBarBg) {
        m_healthBarBg->setVisible(false);
    }

    onDeathStarted();
    setState(MonsterState::Death);

    if (!m_animationTimer.isActive()) {
        finishDeath();
    }
}

void BaseMonster::finishAtGoal()
{
    if (m_dead) {
        return;
    }

    m_dead = true;
    m_blockedBySoldier = false;
    m_moveTimer.stop();

    if (scene()) {
        scene()->removeItem(this);
    }

    emit reachedGoal(this);

    deleteLater();
}

void BaseMonster::setState(MonsterState state)
{
    if (m_state == state) {
        return;
    }

    m_state = state;
    onStateChanged(m_state);
}

QVector<QPointF> BaseMonster::remainingPathFromCurrent() const
{
    QVector<QPointF> remainingPath;
    remainingPath.append(pos());

    for (int i = qMax(0, m_targetIndex); i < m_path.size(); ++i) {
        if (remainingPath.isEmpty() || remainingPath.last() != m_path.at(i)) {
            remainingPath.append(m_path.at(i));
        }
    }

    return remainingPath;
}

int BaseMonster::currentTargetPathIndex() const
{
    const int lastIndex = m_path.isEmpty()
                              ? 0
                              : static_cast<int>(m_path.size()) - 1;
    return qBound(0, m_targetIndex, lastIndex);
}

const QVector<QPointF> &BaseMonster::currentPath() const
{
    return m_path;
}

bool BaseMonster::prepareContinueFromPathIndex(const QVector<QPointF> &path, int currentIndex)
{
    if (m_dead || path.size() < 2) {
        return false;
    }

    m_moveTimer.stop();
    stopMonsterAnimation();

    m_path = path;
    const int boundedCurrentIndex = qBound(0,
                                           currentIndex,
                                           static_cast<int>(m_path.size()) - 2);
    m_targetIndex = boundedCurrentIndex + 1;
    m_blockedBySoldier = false;

    setPos(m_path.at(boundedCurrentIndex));
    setZValue(y() / 10.0);

    return true;
}

bool BaseMonster::playTemporaryMonsterAnimation(const QString &animationName,
                                                bool flipHorizontally,
                                                bool resumeWalkingWhenFinished)
{
    if (m_dead || animationName.isEmpty()) {
        return false;
    }

    m_moveTimer.stop();
    m_resumeWalkingAfterAnimation = resumeWalkingWhenFinished;
    playMonsterAnimation(animationName, false, flipHorizontally);

    if (m_animationFrames.isEmpty()) {
        m_resumeWalkingAfterAnimation = false;
        if (resumeWalkingWhenFinished) {
            restartWalking();
        }
        return false;
    }

    return true;
}

void BaseMonster::onDeathStarted()
{
}

void BaseMonster::onPauseChanged(bool paused)
{
    Q_UNUSED(paused);
}

void BaseMonster::onStateChanged(MonsterState state)
{
    const bool flipHorizontally = (state == MonsterState::WalkLeft ||
                                   state == MonsterState::AttackLeft);

    const QString animationName = animationNameForState(state);
    if (!animationName.isEmpty()) {
        playMonsterAnimation(animationName,
                             state != MonsterState::Death,
                             flipHorizontally,
                             state == MonsterState::Death);
        return;
    }

    stopMonsterAnimation();

    if (!m_idleFrameName.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(m_idleFrameName)) {
            const QPixmap pixmap = cache->frame(m_idleFrameName);
            if (!pixmap.isNull()) {
                applyMonsterFrame(pixmap, flipHorizontally);
                return;
            }
        }
    }

    applyMonsterFrame(pixmap(), flipHorizontally);
}

QString BaseMonster::animationBaseName() const
{
    switch (m_monsterType) {
    case MonsterType::Thug:
        return QStringLiteral("Thug_");
    case MonsterType::Raider:
        return QStringLiteral("Raider_");
    case MonsterType::Wolf:
        return QStringLiteral("Wolf_");
    case MonsterType::Immortal:
        return QStringLiteral("Immortal_");
    case MonsterType::Fallen:
        return QStringLiteral("Fallen_");
    case MonsterType::WaspHornet:
        return QStringLiteral("WaspHornet_");
    case MonsterType::WaspQueen:
        return QStringLiteral("WaspQueen_");
    case MonsterType::Scorpion:
        return QStringLiteral("Scorpion_");
    case MonsterType::Tremor:
        return QStringLiteral("Tremor_");
    case MonsterType::Munra:
        return QStringLiteral("Munra_");
    case MonsterType::Executioner:
        return QStringLiteral("Executioner_");
    case MonsterType::Canibal:
        return QStringLiteral("Canibal_");
    case MonsterType::Gorilla:
        return QStringLiteral("Gorilla_");
    case MonsterType::Hunter:
        return QStringLiteral("Hunter_");
    case MonsterType::Priest:
        return QStringLiteral("Priest_");
    case MonsterType::Shaman:
        return QStringLiteral("Shaman_");
    case MonsterType::Shield:
        return QStringLiteral("Shield_");
    case MonsterType::WingRider:
        return QStringLiteral("WingRider_");
    case MonsterType::Blazefang:
        return QStringLiteral("Blazefang_");
    case MonsterType::Broodguard:
        return QStringLiteral("Broodguard_");
    case MonsterType::Elite:
        return QStringLiteral("Elite_");
    case MonsterType::Myrmidon:
        return QStringLiteral("Myrmidon_");
    case MonsterType::Nightscale:
        return QStringLiteral("Nightscale_");
    case MonsterType::Quetzal:
        return QStringLiteral("Quetzal_");
    case MonsterType::BossEfreeti:
        return QStringLiteral("Boss_Efreeti_");
    case MonsterType::Efreeti:
        return QStringLiteral("Efreeti_");
    case MonsterType::BossCanibal:
        return QStringLiteral("Boss_Canibal_");
    case MonsterType::CanibalOffspring:
        return QStringLiteral("CanibalBoos_Offspring_");
    }

    return QString();
}

QString BaseMonster::animationNameForState(MonsterState state) const
{
    const QString baseName = animationBaseName();
    if (baseName.isEmpty()) {
        return QString();
    }

    switch (state) {
    case MonsterState::WalkRight:
        return baseName + QStringLiteral("runright");
    case MonsterState::WalkLeft:
        return baseName + QStringLiteral("runleft");
    case MonsterState::WalkUp:
        return baseName + QStringLiteral("runup");
    case MonsterState::WalkDown:
        return baseName + QStringLiteral("rundown");
    case MonsterState::AttackLeft:
    case MonsterState::AttackRight:
        return baseName + QStringLiteral("attack");
    case MonsterState::Death:
        return baseName + QStringLiteral("death");
    case MonsterState::None:
        break;
    }

    return QString();
}

MonsterState BaseMonster::walkingStateTowardTarget() const
{
    if (m_targetIndex >= 0 && m_targetIndex < m_path.size()) {
        const QPointF current = pos();
        const QPointF target = m_path.at(m_targetIndex);
        const qreal dx = target.x() - current.x();
        const qreal dy = target.y() - current.y();

        if (qAbs(dx) >= qAbs(dy)) {
            return dx >= 0.0 ? MonsterState::WalkRight : MonsterState::WalkLeft;
        }

        return dy >= 0.0 ? MonsterState::WalkDown : MonsterState::WalkUp;
    }

    switch (m_state) {
    case MonsterState::WalkRight:
    case MonsterState::WalkLeft:
    case MonsterState::WalkUp:
    case MonsterState::WalkDown:
        return m_state;
    case MonsterState::AttackLeft:
        return MonsterState::WalkLeft;
    case MonsterState::AttackRight:
        return MonsterState::WalkRight;
    case MonsterState::Death:
    case MonsterState::None:
        break;
    }

    return MonsterState::WalkRight;
}

void BaseMonster::playMonsterAnimation(const QString &animationName,
                                       bool loop,
                                       bool flipHorizontally,
                                       bool removeWhenFinished)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        stopMonsterAnimation();
        if (removeWhenFinished) {
            finishDeath();
        }
        return;
    }

    m_currentAnimationName = animationName;
    m_animationFrames = clip->frames;
    m_animationFrameIndex = 0;
    m_animationLoops = loop;
    m_removeAfterAnimation = removeWhenFinished;
    m_animationFlipHorizontally = flipHorizontally;

    applyMonsterFrame(m_animationFrames.first(), m_animationFlipHorizontally);

    m_animationTimer.stop();
    m_animationTimer.setInterval(clip->intervalMs);
    if (!m_paused) {
        m_animationTimer.start();
    }
}

void BaseMonster::stopMonsterAnimation()
{
    m_animationTimer.stop();
    m_animationFrames.clear();
    m_animationFrameIndex = 0;
    m_animationLoops = false;
    m_removeAfterAnimation = false;
    m_animationFlipHorizontally = false;
    m_resumeWalkingAfterAnimation = false;
    m_currentAnimationName.clear();
}

void BaseMonster::beginIntroCombatLock()
{
    if (m_introCombatLocked) {
        return;
    }

    m_introCombatLocked = true;
    m_introPreviousCanBeBlockedBySoldier = m_canBeBlockedBySoldier;
    m_introPreviousCanBeTargetedByTower = m_canBeTargetedByTower;
    m_canBeBlockedBySoldier = false;
    m_canBeTargetedByTower = false;
    m_blockedBySoldier = false;
    setHealthBarVisible(false);
}

void BaseMonster::endIntroCombatLock()
{
    if (!m_introCombatLocked) {
        return;
    }

    m_introCombatLocked = false;
    m_canBeBlockedBySoldier = m_introPreviousCanBeBlockedBySoldier;
    m_canBeTargetedByTower = m_introPreviousCanBeTargetedByTower;
    setHealthBarVisible(true);
}

void BaseMonster::advanceMonsterAnimationFrame()
{
    if (m_paused) {
        return;
    }

    if (m_animationFrames.isEmpty()) {
        m_animationTimer.stop();
        if (m_removeAfterAnimation) {
            finishDeath();
        }
        return;
    }

    ++m_animationFrameIndex;

    if (m_animationFrameIndex >= m_animationFrames.size()) {
        if (m_animationLoops) {
            m_animationFrameIndex = 0;
        } else {
            m_animationTimer.stop();
            m_animationFrameIndex = m_animationFrames.size() - 1;
            applyMonsterFrame(m_animationFrames.at(m_animationFrameIndex),
                              m_animationFlipHorizontally);

            if (m_removeAfterAnimation) {
                finishDeath();
                return;
            }

            if (m_resumeWalkingAfterAnimation) {
                m_resumeWalkingAfterAnimation = false;
                endIntroCombatLock();
                restartWalking();
            }
            return;
        }
    }

    applyMonsterFrame(m_animationFrames.at(m_animationFrameIndex),
                      m_animationFlipHorizontally);
}

void BaseMonster::applyMonsterFrame(const QPixmap &sourcePixmap, bool flipHorizontally)
{
    if (sourcePixmap.isNull()) {
        return;
    }

    QPixmap pixmap = sourcePixmap;
    if (flipHorizontally) {
        QTransform transform;
        transform.scale(-1.0, 1.0);
        pixmap = pixmap.transformed(transform, Qt::SmoothTransformation);
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0, -pixmap.height() / 2.0);
    setTransform(QTransform(), false);
}

void BaseMonster::removeFromSceneAndDelete()
{
    m_moveTimer.stop();
    m_animationTimer.stop();

    if (scene()) {
        scene()->removeItem(this);
    }

    deleteLater();
}

void BaseMonster::finishDeath()
{
    m_moveTimer.stop();
    m_animationTimer.stop();

    if (scene()) {
        scene()->removeItem(this);
    }

    emit killed(this);

    deleteLater();
}
