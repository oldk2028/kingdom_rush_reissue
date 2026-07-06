#include "Bullet/Lava.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QRectF>

namespace
{
constexpr int kFadeSteps = 25;
constexpr int kFadeIntervalMs = 40;
}

Lava::Lava(QGraphicsItem *parent)
    : Bullet(parent),
      m_fadeStep(0),
      m_fadeTimerWasActiveBeforePause(false)
{
    const QPixmap pixmap = lavaPixmap();
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
    setScale(2.0);
    setOpacity(1.0);
    setTransformationMode(Qt::SmoothTransformation);
    setZValue(230.0);

    connect(&m_fadeTimer, &QTimer::timeout,
            this, [this]() { advanceFade(); });
}

void Lava::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    m_fadeStep = 0;
    setOpacity(1.0);
    setVisible(true);
    m_fadeTimer.start(kFadeIntervalMs);
}

void Lava::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_fadeTimerWasActiveBeforePause = m_fadeTimer.isActive();
        m_fadeTimer.stop();
        return;
    }

    if (m_fadeTimerWasActiveBeforePause) {
        m_fadeTimer.start(kFadeIntervalMs);
    }
}

QPixmap Lava::lavaPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(QStringLiteral("EarthquakeTower_Lava.png"))) {
        const QPixmap pixmap = cache->frame(QStringLiteral("EarthquakeTower_Lava.png"));
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return fallbackPixmap();
}

QPixmap Lava::fallbackPixmap() const
{
    QPixmap pixmap(190, 144);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(225, 85, 35, 185)));
    painter.setPen(QPen(QColor(255, 190, 70, 210), 4));
    painter.drawEllipse(QRectF(18, 20, 154, 96));
    painter.setBrush(QBrush(QColor(255, 190, 70, 190)));
    painter.drawEllipse(QRectF(54, 46, 80, 38));

    return pixmap;
}

void Lava::advanceFade()
{
    if (m_paused || m_removing) {
        return;
    }

    ++m_fadeStep;
    const qreal opacity = qMax<qreal>(0.0, 1.0 - static_cast<qreal>(m_fadeStep) /
                                             static_cast<qreal>(kFadeSteps));
    setOpacity(opacity);

    if (m_fadeStep >= kFadeSteps) {
        m_fadeTimer.stop();
        removeBullet();
    }
}
