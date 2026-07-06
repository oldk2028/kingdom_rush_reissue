#include "Soldier/ReinforceSoldier.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>
#include <QtGlobal>

namespace
{
constexpr int kReinforcementLifetimeMs = 20000;
constexpr int kDepartureFadeIntervalMs = 50;
constexpr int kDepartureFadeSteps = 10;
}

ReinforceSoldier::ReinforceSoldier(Variant variant,
                                   QGraphicsItem *parent)
    : BaseSoldier(parent),
      m_variant(variant),
      m_lifetimeRemainingMs(kReinforcementLifetimeMs),
      m_departureStep(0),
      m_lifetimeWasActiveBeforePause(false),
      m_departureWasActiveBeforePause(false),
      m_departing(false)
{

    setSoldierStats(1, 10, 80);
    setupSoldierVisual(createSoldierPixmap());

    m_lifetimeTimer.setSingleShot(true);
    connect(&m_lifetimeTimer, &QTimer::timeout,
            this, &ReinforceSoldier::leaveBattlefield);

    m_departureTimer.setInterval(kDepartureFadeIntervalMs);
    connect(&m_departureTimer, &QTimer::timeout,
            this, &ReinforceSoldier::advanceDepartureFade);
}

ReinforceSoldier::~ReinforceSoldier()
{
    m_lifetimeTimer.stop();
    m_departureTimer.stop();
}

void ReinforceSoldier::startLifetime()
{
    if (isDead() || m_departing) {
        return;
    }

    m_lifetimeRemainingMs = kReinforcementLifetimeMs;
    m_lifetimeTimer.start(m_lifetimeRemainingMs);
}

void ReinforceSoldier::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        m_lifetimeWasActiveBeforePause = m_lifetimeTimer.isActive();
        m_departureWasActiveBeforePause = m_departureTimer.isActive();

        if (m_lifetimeWasActiveBeforePause) {
            const int remaining = m_lifetimeTimer.remainingTime();
            if (remaining >= 0) {
                m_lifetimeRemainingMs = remaining;
            }
            m_lifetimeTimer.stop();
        }

        if (m_departureWasActiveBeforePause) {
            m_departureTimer.stop();
        }

        BaseSoldier::setPaused(true);
        return;
    }

    BaseSoldier::setPaused(false);

    if (m_lifetimeWasActiveBeforePause && !m_departing && !isDead() &&
        m_lifetimeRemainingMs > 0) {
        m_lifetimeTimer.start(m_lifetimeRemainingMs);
    }

    if (m_departureWasActiveBeforePause && m_departing && !isDead()) {
        m_departureTimer.start();
    }

    m_lifetimeWasActiveBeforePause = false;
    m_departureWasActiveBeforePause = false;
}

QString ReinforceSoldier::idleFrameName() const
{
    return m_variant == Variant::Spearman
               ? QStringLiteral("reinforce_C0_0001.png")
               : QStringLiteral("reinforce_B0_0001.png");
}

QString ReinforceSoldier::runAnimationName() const
{
    return m_variant == Variant::Spearman
               ? QStringLiteral("reinforce1_run")
               : QStringLiteral("reinforce2_run");
}

QString ReinforceSoldier::attackAnimationName() const
{
    return m_variant == Variant::Spearman
               ? QStringLiteral("reinforce1_attack")
               : QStringLiteral("reinforce2_attack");
}

QString ReinforceSoldier::deathAnimationName() const
{

    return m_variant == Variant::Spearman
               ? QStringLiteral("reinforce1_death")
               : QStringLiteral("reinforce2_death");
}

bool ReinforceSoldier::removeAfterDeath() const
{
    return true;
}

void ReinforceSoldier::leaveBattlefield()
{
    if (m_departing || isDead()) {
        return;
    }

    m_departing = true;
    m_lifetimeTimer.stop();
    stopSoldierActivity();

    m_departureStep = 0;
    m_departureTimer.start();
}

void ReinforceSoldier::advanceDepartureFade()
{
    if (!m_departing || isDead()) {
        m_departureTimer.stop();
        return;
    }

    ++m_departureStep;
    setOpacity(qMax<qreal>(0.0,
                           1.0 - static_cast<qreal>(m_departureStep)
                                     / kDepartureFadeSteps));

    if (m_departureStep < kDepartureFadeSteps) {
        return;
    }

    m_departureTimer.stop();
    removeSoldier();
}

QPixmap ReinforceSoldier::createSoldierPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    const QString frameName = idleFrameName();

    if (cache && cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(34, 46);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(m_variant == Variant::Spearman
                                ? QColor(63, 107, 160)
                                : QColor(156, 83, 54)));
    painter.setPen(QPen(QColor(45, 35, 28), 2));
    painter.drawRoundedRect(QRectF(9, 20, 16, 19), 4, 4);

    painter.setBrush(QBrush(QColor(224, 184, 128)));
    painter.drawEllipse(QRectF(10, 7, 14, 14));

    painter.setPen(QPen(QColor(85, 75, 60), 3));
    if (m_variant == Variant::Spearman) {
        painter.drawLine(QPointF(27, 34), QPointF(31, 4));
    } else {
        painter.drawLine(QPointF(25, 22), QPointF(31, 8));
    }

    return pixmap;
}
