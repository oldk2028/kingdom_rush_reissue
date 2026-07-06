#include "Bullet/EarthquakeSmoke.h"

#include "Data/AnimationManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsPixmapItem>
#include <QPainter>
#include <QPen>
#include <QPointF>
#include <QRectF>
#include <QSize>
#include <QTimer>

namespace
{
const QVector<QPointF> kSmokeOffsets = {
    QPointF(0.0, -90.0),
    QPointF(60.0, -60.0),
    QPointF(120.0, -30.0),
    QPointF(120.0, 0.0),
    QPointF(120.0, 30.0),
    QPointF(60.0, 60.0),
    QPointF(0.0, 90.0),
    QPointF(-60.0, -60.0),
    QPointF(-120.0, -30.0),
    QPointF(-120.0, 0.0),
    QPointF(-120.0, 30.0),
    QPointF(-60.0, 60.0)
};
}

EarthquakeSmoke::EarthquakeSmoke(QGraphicsItem *parent)
    : Bullet(parent),
      m_frameIndex(0),
      m_intervalMs(40),
      m_animationTimerWasActiveBeforePause(false)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("EarthquakeTower_hitsmoke"));

    if (clip && clip->isValid()) {
        m_frames = clip->frames;
        m_intervalMs = clip->intervalMs;
    }

    if (m_frames.isEmpty()) {
        SpriteFrameCache *cache = SpriteFrameCache::instance();
        if (cache->contains(QStringLiteral("EarthquakeTower_HitSmoke_0015.png"))) {
            const QPixmap pixmap = cache->frame(QStringLiteral("EarthquakeTower_HitSmoke_0015.png"));
            if (!pixmap.isNull()) {
                m_frames.push_back(pixmap);
            }
        }
    }

    if (m_frames.isEmpty()) {
        m_frames.push_back(fallbackPixmap());
    }

    for (const QPointF &offset : kSmokeOffsets) {
        QGraphicsPixmapItem *smoke = new QGraphicsPixmapItem(this);
        smoke->setTransformationMode(Qt::SmoothTransformation);
        smoke->setPos(offset);
        smoke->setZValue(1.0);
        smoke->setVisible(false);
        m_smokes.push_back(smoke);
    }

    applyFrameToAll(m_frames.first());

    connect(&m_animationTimer, &QTimer::timeout,
            this, [this]() { advanceFrame(); });
}

void EarthquakeSmoke::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    m_frameIndex = 0;
    applyFrameToAll(m_frames.first());

    for (QGraphicsPixmapItem *smoke : m_smokes) {
        if (smoke) {
            smoke->setVisible(true);
        }
    }

    m_animationTimer.start(m_intervalMs);
}

void EarthquakeSmoke::setPaused(bool paused)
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

void EarthquakeSmoke::advanceFrame()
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

    applyFrameToAll(m_frames.at(m_frameIndex));
}

QPixmap EarthquakeSmoke::fallbackPixmap() const
{
    QPixmap pixmap(60, 42);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(155, 145, 125, 160)));
    painter.setPen(QPen(QColor(100, 95, 85, 120), 2));
    painter.drawEllipse(QRectF(4, 8, 52, 24));
    painter.drawEllipse(QRectF(14, 2, 32, 26));

    return pixmap;
}

void EarthquakeSmoke::applyFrameToAll(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    for (QGraphicsPixmapItem *smoke : m_smokes) {
        if (!smoke) {
            continue;
        }

        smoke->setPixmap(pixmap);
        smoke->setOffset(-pixmap.width() / 2.0,
                         -pixmap.height() / 2.0);
    }
}
