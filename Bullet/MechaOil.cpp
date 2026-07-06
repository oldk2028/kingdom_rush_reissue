#include "Bullet/MechaOil.h"

#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QBrush>
#include <QColor>
#include <QLineF>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QRectF>

namespace
{
constexpr qreal kOilRadius = 100.0;
constexpr int kOilSlowDurationMs = 3000;
constexpr qreal kOilSlowReduction = 15.0;
constexpr int kOilVisibleMs = 2000;
constexpr int kOilFadeSteps = 25;
constexpr int kOilFadeIntervalMs = 40;
}

MechaOil::MechaOil(QGraphicsItem *parent)
    : Bullet(parent),
      m_fadeStep(0),
      m_lifeTimerWasActiveBeforePause(false),
      m_fadeTimerWasActiveBeforePause(false)
{
    const QPixmap pixmap = oilPixmap();
    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setZValue(240.0);

    m_lifeTimer.setSingleShot(true);
    connect(&m_lifeTimer, &QTimer::timeout,
            this, [this]() {
                m_fadeStep = 0;
                m_fadeTimer.start(kOilFadeIntervalMs);
            });

    connect(&m_fadeTimer, &QTimer::timeout,
            this, [this]() { advanceFade(); });
}

void MechaOil::shoot()
{
    if (m_paused || m_removing) {
        return;
    }

    setOpacity(1.0);
    applySlow();
    m_lifeTimer.start(kOilVisibleMs);
}

void MechaOil::setPaused(bool paused)
{
    if (m_paused == paused || m_removing) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_lifeTimerWasActiveBeforePause = m_lifeTimer.isActive();
        m_fadeTimerWasActiveBeforePause = m_fadeTimer.isActive();
        m_lifeTimer.stop();
        m_fadeTimer.stop();
        return;
    }

    if (m_lifeTimerWasActiveBeforePause) {
        m_lifeTimer.start(kOilVisibleMs);
    }
    if (m_fadeTimerWasActiveBeforePause) {
        m_fadeTimer.start(kOilFadeIntervalMs);
    }
}

QPixmap MechaOil::oilPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(QStringLiteral("Mecha_Shit.png"))) {
        const QPixmap pixmap = cache->frame(QStringLiteral("Mecha_Shit.png"));
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return fallbackPixmap();
}

QPixmap MechaOil::fallbackPixmap() const
{
    QPixmap pixmap(96, 64);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(QColor(80, 95, 55, 150)));
    painter.setPen(QPen(QColor(45, 60, 30, 120), 2));
    painter.drawEllipse(QRectF(8, 14, 80, 36));
    painter.setBrush(QBrush(QColor(130, 150, 70, 120)));
    painter.drawEllipse(QRectF(28, 24, 36, 14));

    return pixmap;
}

void MechaOil::applySlow()
{
    const QPointF center = scenePos();
    const auto monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monsterPointer : monsters) {
        BaseMonster *monster = monsterPointer.data();

        if (!monster || monster->isDead() || !monster->canBeBlockedBySoldier()) {
            continue;
        }

        if (QLineF(center, monster->centerPos()).length() <= kOilRadius) {
            monster->applySlow(kOilSlowDurationMs, kOilSlowReduction);
        }
    }
}

void MechaOil::advanceFade()
{
    if (m_paused || m_removing) {
        return;
    }

    ++m_fadeStep;
    setOpacity(qMax<qreal>(0.0,
                           1.0 - static_cast<qreal>(m_fadeStep) /
                                     static_cast<qreal>(kOilFadeSteps)));

    if (m_fadeStep >= kOilFadeSteps) {
        m_fadeTimer.stop();
        removeBullet();
    }
}
