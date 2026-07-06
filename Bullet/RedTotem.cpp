#include "Bullet/RedTotem.h"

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
constexpr qreal kRedTotemRadius = 80.0;
constexpr int kRedTotemDamage = 100;
}

RedTotem::RedTotem(QGraphicsItem *parent)
    : Bullet(parent),
      m_intervalMs(40),
      m_frameIndex(0),
      m_boomed(false),
      m_animationTimerWasActiveBeforePause(false)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("TotemTower_RedTotem"));
    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_intervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("TotemTower_RedTotem_0001.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("TotemTower_RedTotem_0001.png"));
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
    setZValue(260);

    connect(&m_animationTimer, &QTimer::timeout,
            this, [this]() { advanceFrame(); });
}

void RedTotem::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    m_frameIndex = 0;
    m_boomed = false;
    setPixmap(m_frames.first());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    m_animationTimer.start(m_intervalMs);
}

void RedTotem::setPaused(bool paused)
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

void RedTotem::advanceFrame()
{
    if (m_paused || m_removing) {
        return;
    }

    ++m_frameIndex;
    if (m_frameIndex >= m_frames.size()) {
        boom();
        removeBullet();
        return;
    }

    setPixmap(m_frames.at(m_frameIndex));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
}

void RedTotem::boom()
{
    if (m_boomed) {
        return;
    }

    m_boomed = true;

    const QPointF center = scenePos();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();
        if (!monster || monster->isDead() || !monster->canBeTargetedByTower()) {
            continue;
        }

        if (QLineF(center, monster->centerPos()).length() <= kRedTotemRadius) {

            monster->takeDirectDamage(kRedTotemDamage);
        }
    }
}

QPixmap RedTotem::fallbackPixmap() const
{
    QPixmap pixmap(80, 80);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(205, 70, 45, 120)));
    painter.setPen(QPen(QColor(170, 40, 30), 3));
    painter.drawEllipse(QRectF(8, 8, 64, 64));
    painter.setPen(QPen(Qt::white, 2));
    painter.drawText(QRectF(0, 0, 80, 80), Qt::AlignCenter, "R");

    return pixmap;
}
