#include "Sprite/BuildProgressItem.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QtGlobal>

BuildProgressItem::BuildProgressItem(const QString &constructingFrameName,
                                     QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_barBackgroundItem(nullptr),
    m_barItem(nullptr),
    m_durationMs(500),
    m_valid(false)
{
    const QPixmap constructingPixmap =
        loadFrameOrFallback(constructingFrameName,
                            createFallbackConstructingPixmap());

    if (constructingPixmap.isNull()) {
        return;
    }

    setPixmap(constructingPixmap);
    setOffset(-constructingPixmap.width() / 2.0,
              -constructingPixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);

    setupBarItems();

    m_valid = !pixmap().isNull() &&
              m_barBackgroundItem &&
              m_barItem &&
              !m_barFullPixmap.isNull();

    connect(&m_timer, &QTimer::timeout,
            this, &BuildProgressItem::updateProgress);
}

bool BuildProgressItem::isValid() const
{
    return m_valid;
}

void BuildProgressItem::start(int durationMs)
{
    if (!isValid()) {
        return;
    }

    m_durationMs = qMax(1, durationMs);

    setProgress(0.0);
    show();

    m_elapsedTimer.restart();
    m_timer.start(16);
}

void BuildProgressItem::stop()
{
    m_timer.stop();
}

void BuildProgressItem::updateProgress()
{
    if (!isValid()) {
        stop();
        return;
    }

    const qreal progress =
        qMin<qreal>(1.0,
                    static_cast<qreal>(m_elapsedTimer.elapsed()) /
                        static_cast<qreal>(m_durationMs));

    setProgress(progress);

    if (progress >= 1.0) {
        stop();
    }
}

QPixmap BuildProgressItem::loadFrameOrFallback(const QString &frameName,
                                               const QPixmap &fallback) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (!frameName.isEmpty() && cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return fallback;
}

void BuildProgressItem::setupBarItems()
{
    const QPixmap barBackgroundPixmap =
        loadFrameOrFallback("buildbar_bg.png",
                            createFallbackBarBackgroundPixmap());

    m_barFullPixmap =
        loadFrameOrFallback("buildbar.png",
                            createFallbackBarPixmap());

    if (barBackgroundPixmap.isNull() || m_barFullPixmap.isNull()) {
        return;
    }

    m_barBackgroundItem = new QGraphicsPixmapItem(this);
    m_barBackgroundItem->setPixmap(barBackgroundPixmap);
    m_barBackgroundItem->setOffset(-barBackgroundPixmap.width() / 2.0,
                                   -barBackgroundPixmap.height() / 2.0);
    m_barBackgroundItem->setTransformationMode(Qt::SmoothTransformation);


    m_barBackgroundItem->setPos(0.0, 10.0);
    m_barBackgroundItem->setZValue(5);

    m_barItem = new QGraphicsPixmapItem(m_barBackgroundItem);
    m_barItem->setTransformationMode(Qt::SmoothTransformation);
    m_barItem->setZValue(6);

    setProgress(0.0);
}

void BuildProgressItem::setProgress(qreal progress)
{
    if (!m_barItem || m_barFullPixmap.isNull()) {
        return;
    }

    progress = qBound<qreal>(0.0, progress, 1.0);

    const int fullWidth = m_barFullPixmap.width();
    const int fullHeight = m_barFullPixmap.height();
    const int visibleWidth = qBound(0,
                                    qRound(fullWidth * progress),
                                    fullWidth);

    if (visibleWidth <= 0) {
        QPixmap emptyPixmap(1, fullHeight);
        emptyPixmap.fill(Qt::transparent);

        m_barItem->setPixmap(emptyPixmap);
        m_barItem->setOffset(0.0, -fullHeight / 2.0);
        m_barItem->setPos(-fullWidth / 2.0, 0.0);
        return;
    }

    const QPixmap visiblePixmap =
        m_barFullPixmap.copy(0, 0, visibleWidth, fullHeight);

    m_barItem->setPixmap(visiblePixmap);


    m_barItem->setOffset(0.0, -visiblePixmap.height() / 2.0);
    m_barItem->setPos(-fullWidth / 2.0, 0.0);
}

QPixmap BuildProgressItem::createFallbackConstructingPixmap() const
{
    QPixmap pixmap(72, 72);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(105, 72, 42)));
    painter.setPen(QPen(QColor(45, 30, 18), 3));
    painter.drawRoundedRect(QRectF(14, 38, 44, 22), 6, 6);

    painter.setBrush(QBrush(QColor(155, 110, 62)));
    painter.drawRoundedRect(QRectF(20, 22, 32, 24), 5, 5);

    painter.setPen(QPen(QColor(240, 220, 130), 4));
    painter.drawLine(QPointF(18, 20), QPointF(54, 56));
    painter.drawLine(QPointF(54, 20), QPointF(18, 56));

    return pixmap;
}

QPixmap BuildProgressItem::createFallbackBarBackgroundPixmap() const
{
    QPixmap pixmap(46, 10);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(45, 35, 25)));
    painter.setPen(QPen(QColor(20, 15, 10), 2));
    painter.drawRoundedRect(QRectF(1, 1, 44, 8), 3, 3);

    return pixmap;
}

QPixmap BuildProgressItem::createFallbackBarPixmap() const
{
    QPixmap pixmap(40, 6);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(240, 190, 55)));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(QRectF(0, 0, 40, 6), 2, 2);

    return pixmap;
}
