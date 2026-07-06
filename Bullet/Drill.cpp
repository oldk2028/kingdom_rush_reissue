#include "Bullet/Drill.h"

#include "Data/AnimationManager.h"
#include "Data/GameManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QRectF>

namespace
{
constexpr int kDrillDamage = 100;
constexpr int kDrillHitDelayMs = 500;
}

Drill::Drill(QGraphicsItem *parent)
    : Bullet(parent),
      m_frameIndex(0),
      m_intervalMs(40),
      m_animationTimerWasActiveBeforePause(false),
      m_hitTimerWasActiveBeforePause(false),
      m_monsterToBeDrilled(nullptr),
      m_hitApplied(false)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("EarthquakeTower_drill"));

    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_intervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("EarthquakeTower_drill_0001.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("EarthquakeTower_drill_0001.png"));
            if (!pixmap.isNull()) {
                m_frames.push_back(pixmap);
            }
        }
    }

    if (m_frames.isEmpty()) {
        m_frames.push_back(fallbackPixmap());
    }

    applyFrame(m_frames.first());
    setTransformationMode(Qt::SmoothTransformation);

    m_hitTimer.setSingleShot(true);

    connect(&m_animationTimer, &QTimer::timeout,
            this, [this]() { advanceAnimationFrame(); });
    connect(&m_hitTimer, &QTimer::timeout,
            this, [this]() { drillMonster(); });
}

void Drill::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    BaseMonster *monster = findDrillTarget();
    if (!monster) {
        removeBullet();
        return;
    }

    m_monsterToBeDrilled = monster;
    setPos(monster->centerPos());
    setZValue(pos().y() / 10.0 + 245.0);

    m_frameIndex = 0;
    m_hitApplied = false;
    applyFrame(m_frames.first());

    m_animationTimer.start(m_intervalMs);
    m_hitTimer.start(kDrillHitDelayMs);
}

void Drill::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_animationTimerWasActiveBeforePause = m_animationTimer.isActive();
        m_hitTimerWasActiveBeforePause = m_hitTimer.isActive();
        m_animationTimer.stop();
        m_hitTimer.stop();
        return;
    }

    if (m_animationTimerWasActiveBeforePause) {
        m_animationTimer.start(m_intervalMs);
    }

    if (m_hitTimerWasActiveBeforePause && !m_hitApplied) {

        m_hitTimer.start(kDrillHitDelayMs);
    }
}

BaseMonster *Drill::findDrillTarget() const
{
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead()) {
            continue;
        }

        if (monster->canBeBlockedBySoldier()) {
            return monster;
        }
    }

    return nullptr;
}

void Drill::advanceAnimationFrame()
{
    if (m_paused || m_removing || m_frames.isEmpty()) {
        return;
    }

    ++m_frameIndex;

    if (m_frameIndex >= m_frames.size()) {
        m_animationTimer.stop();
        removeBullet();
        return;
    }

    applyFrame(m_frames.at(m_frameIndex));
}

void Drill::drillMonster()
{
    if (m_paused || m_removing || m_hitApplied) {
        return;
    }

    m_hitApplied = true;
    SoundManager::playEarthquakeDrillOut();

    BaseMonster *monster = m_monsterToBeDrilled.data();
    if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
        return;
    }

    monster->takeDirectDamage(kDrillDamage);
}

QPixmap Drill::fallbackPixmap() const
{
    QPixmap pixmap(42, 28);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(185, 155, 90)));
    painter.setPen(QPen(QColor(80, 60, 35), 2));
    painter.drawPolygon(QPolygonF{
        QPointF(4, 14),
        QPointF(20, 4),
        QPointF(38, 14),
        QPointF(20, 24)
    });
    painter.drawLine(QPointF(10, 14), QPointF(34, 14));

    return pixmap;
}

void Drill::applyFrame(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
}
