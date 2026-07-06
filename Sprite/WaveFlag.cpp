#include "Sprite/WaveFlag.h"

#include "Data/SpriteFrameCache.h"

#include <algorithm>
#include <cmath>

#include <QBrush>
#include <QColor>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QtMath>

WaveFlag::WaveFlag(QGraphicsItem *parent)
    : QGraphicsObject(parent),
      m_percentage(0.0),
      m_isShown(false),
      m_selected(false),
      m_paused(false),
      m_timerWasActiveBeforePause(false),
      m_progressStep(0)
{
    loadPixmaps();

    const qreal width = std::max({qreal(m_progressPixmap.width()),
                                  qreal(m_flagPixmap.width()),
                                  qreal(m_selectedPixmap.width()),
                                  qreal(48)});
    const qreal height = std::max({qreal(m_progressPixmap.height()),
                                   qreal(m_flagPixmap.height()),
                                   qreal(m_selectedPixmap.height()),
                                   qreal(48)});

    m_bounds = QRectF(-width / 2.0, -height / 2.0, width, height);

    setAcceptedMouseButtons(Qt::LeftButton);
    setScale(0.8);
    setVisible(false);
    m_timer.setTimerType(Qt::PreciseTimer);

    connect(&m_timer, &QTimer::timeout,
            this, &WaveFlag::advanceRespiration);
}

void WaveFlag::loadPixmaps()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(QStringLiteral("waveFlag_0003.png"))) {
        m_progressPixmap = cache->frame(QStringLiteral("waveFlag_0003.png"));
    }

    if (cache->contains(QStringLiteral("waveFlag_0001.png"))) {
        m_flagPixmap = cache->frame(QStringLiteral("waveFlag_0001.png"));
    }

    if (cache->contains(QStringLiteral("waveFlag_selected.png"))) {
        m_selectedPixmap = cache->frame(QStringLiteral("waveFlag_selected.png"));
    }

    if (m_progressPixmap.isNull()) {
        m_progressPixmap = QPixmap(48, 48);
        m_progressPixmap.fill(Qt::transparent);
        QPainter painter(&m_progressPixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(QBrush(QColor(230, 80, 40, 180)));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QRectF(4, 4, 40, 40));
    }

    if (m_flagPixmap.isNull()) {
        m_flagPixmap = QPixmap(48, 48);
        m_flagPixmap.fill(Qt::transparent);
        QPainter painter(&m_flagPixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(QBrush(QColor(245, 215, 90)));
        painter.setPen(QPen(QColor(70, 40, 20), 2));
        painter.drawEllipse(QRectF(8, 8, 32, 32));
        painter.drawText(QRectF(0, 0, 48, 48), Qt::AlignCenter, QStringLiteral("!"));
    }

    if (m_selectedPixmap.isNull()) {
        m_selectedPixmap = QPixmap(48, 48);
        m_selectedPixmap.fill(Qt::transparent);
        QPainter painter(&m_selectedPixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor(255, 255, 120), 4));
        painter.drawEllipse(QRectF(4, 4, 40, 40));
    }
}

QRectF WaveFlag::pixmapRect(const QPixmap &pixmap) const
{
    return QRectF(-pixmap.width() / 2.0,
                  -pixmap.height() / 2.0,
                  pixmap.width(),
                  pixmap.height());
}

QRectF WaveFlag::boundingRect() const
{
    return m_bounds;
}

void WaveFlag::paint(QPainter *painter,
                     const QStyleOptionGraphicsItem *option,
                     QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    if (!m_progressPixmap.isNull() && m_percentage > 0.0) {
        const QRectF progressRect = pixmapRect(m_progressPixmap);
        QPainterPath radialClip;
        radialClip.moveTo(0, 0);
        radialClip.arcTo(progressRect, 90.0, -360.0 * qBound<qreal>(0.0, m_percentage, 100.0) / 100.0);
        radialClip.closeSubpath();

        painter->save();
        painter->setClipPath(radialClip);
        painter->drawPixmap(progressRect.topLeft(), m_progressPixmap);
        painter->restore();
    }

    if (!m_flagPixmap.isNull()) {
        painter->drawPixmap(pixmapRect(m_flagPixmap).topLeft(), m_flagPixmap);
    }

    if (m_selected && !m_selectedPixmap.isNull()) {
        painter->drawPixmap(pixmapRect(m_selectedPixmap).topLeft(), m_selectedPixmap);
    }
}

qreal WaveFlag::wavePercentage() const
{
    return m_percentage;
}

bool WaveFlag::isShown() const
{
    return m_isShown;
}

bool WaveFlag::isSelected() const
{
    return m_selected;
}

void WaveFlag::restartWaveFlag()
{
    m_isShown = true;
    m_selected = false;
    m_percentage = 0.0;
    m_paused = false;
    m_timerWasActiveBeforePause = false;
    m_progressStep = 0;
    setScale(0.8);
    setVisible(true);
    update();
    m_animationClock.restart();
    m_timer.start(16);
}

void WaveFlag::stopRespiration()
{
    m_percentage = 100.0;
    m_isShown = false;
    m_selected = false;
    setVisible(false);
    m_timer.stop();
    update();
}

void WaveFlag::resetAfterWaveStarted()
{
    m_percentage = 0.0;
    m_isShown = false;
    m_selected = false;
    m_progressStep = 0;
    setScale(0.8);
    setVisible(false);
    m_timer.stop();
    update();
}

void WaveFlag::setWavePercentage(qreal percentage)
{
    m_percentage = qBound<qreal>(0.0, percentage, 100.0);
    update();
}

void WaveFlag::setSelected(bool selected)
{
    m_selected = selected;
    update();
}

void WaveFlag::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_timerWasActiveBeforePause = m_timer.isActive();
        m_timer.stop();
        return;
    }

    if (m_timerWasActiveBeforePause && m_isShown && !m_timer.isActive()) {
        m_progressStep = 0;
        m_animationClock.restart();
        m_timer.start(16);
    }
}

void WaveFlag::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_isShown) {
        event->accept();
        emit clicked(this);
        return;
    }

    QGraphicsObject::mousePressEvent(event);
}

void WaveFlag::advanceRespiration()
{
    if (m_paused) {
        return;
    }

    if (!m_isShown) {
        m_timer.stop();
        return;
    }

    const qint64 elapsedMs = m_animationClock.isValid() ? m_animationClock.elapsed() : 0;
    const int currentStep = static_cast<int>(elapsedMs / 500);

    if (currentStep > m_progressStep) {
        m_percentage = qMin<qreal>(100.0,
                                   m_percentage + 2.5 * (currentStep - m_progressStep));
        m_progressStep = currentStep;
    }



    const qreal halfCycleMs = 250.0;
    const qreal cycleMs = halfCycleMs * 2.0;
    const qreal cyclePosition = std::fmod(static_cast<qreal>(elapsedMs), cycleMs);
    const bool shrinking = cyclePosition < halfCycleMs;
    const qreal localT = shrinking
                             ? cyclePosition / halfCycleMs
                             : (cyclePosition - halfCycleMs) / halfCycleMs;
    const qreal eased = 0.5 - 0.5 * qCos(M_PI * qBound<qreal>(0.0, localT, 1.0));
    const qreal fromScale = shrinking ? 0.8 : 0.6;
    const qreal toScale = shrinking ? 0.6 : 0.8;

    setScale(fromScale + (toScale - fromScale) * eased);

    if (m_percentage >= 100.0) {
        m_isShown = false;
        m_selected = false;
        setVisible(false);
        m_timer.stop();
    }

    update();
}
