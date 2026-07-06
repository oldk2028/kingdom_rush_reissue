#include "Bullet/VioletTotem.h"

#include "Data/AnimationManager.h"
#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsScene>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QtGlobal>

namespace
{
constexpr qreal kVioletTotemRadius = 50.0;
constexpr int kVioletSlowDurationMs = 3000;
constexpr qreal kVioletSlowReduction = 10.0;
}

VioletTotem::VioletTotem(QGraphicsItem *parent)
    : Bullet(parent),
      m_intervalMs(100),
      m_frameIndex(0),
      m_boomed(false),
      m_animationTimerWasActiveBeforePause(false)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("TotemTower_VioletTotem"));
    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_intervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("TotemTower_VioletTotem_0001.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("TotemTower_VioletTotem_0001.png"));
            if (!pixmap.isNull()) {
                m_frames.push_back(pixmap);
            }
        }
    }

    if (m_frames.isEmpty()) {
        m_frames.push_back(fallbackPixmap());
    }

    setPixmap(m_frames.first());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setZValue(259);

    connect(&m_animationTimer, &QTimer::timeout,
            this, [this]() { advanceFrame(); });
}

void VioletTotem::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    m_frameIndex = 0;
    m_boomed = false;
    setPixmap(m_frames.first());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);


    boom();
    m_animationTimer.start(m_intervalMs);
}

void VioletTotem::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    m_paused = paused;
    if (m_paused) {
        m_animationTimerWasActiveBeforePause = m_animationTimer.isActive();
        m_animationTimer.stop();
        return;
    }

    if (m_animationTimerWasActiveBeforePause) {
        m_animationTimer.start(m_intervalMs);
    }
}

void VioletTotem::advanceFrame()
{
    if (m_paused || m_removing) {
        return;
    }

    ++m_frameIndex;
    if (m_frameIndex >= m_frames.size()) {
        removeBullet();
        return;
    }

    setPixmap(m_frames.at(m_frameIndex));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
}

void VioletTotem::boom()
{
    if (m_boomed) {
        return;
    }

    m_boomed = true;

    const QPointF center = scenePos();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
            continue;
        }

        if (QLineF(center, monster->centerPos()).length() <= kVioletTotemRadius) {
            monster->applySlow(kVioletSlowDurationMs, kVioletSlowReduction);
        }
    }
}

QPixmap VioletTotem::fallbackPixmap() const
{
    QPixmap pixmap(80, 80);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(125, 70, 205, 120)));
    painter.setPen(QPen(QColor(95, 45, 170), 3));
    painter.drawEllipse(QRectF(8, 8, 64, 64));
    painter.setPen(QPen(Qt::white, 2));
    painter.drawText(QRectF(0, 0, 80, 80), Qt::AlignCenter, "V");

    return pixmap;
}
