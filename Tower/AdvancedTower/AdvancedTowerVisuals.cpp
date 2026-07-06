#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"

#include "Data/AnimationManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QGraphicsPixmapItem>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>
#include <QTimer>

#include <memory>

namespace AdvancedTowerVisuals
{
QPixmap frameOrFallback(const QString &frameName,
                        const QSize &size,
                        const QColor &fill,
                        const QString &label)
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(fill));
    painter.setPen(QPen(QColor(35, 25, 20), 3));
    painter.drawRoundedRect(QRectF(5, 8, size.width() - 10, size.height() - 16), 8, 8);
    painter.setPen(QPen(Qt::white, 2));
    painter.drawText(QRectF(0, 0, size.width(), size.height()), Qt::AlignCenter, label);

    return pixmap;
}

QGraphicsPixmapItem *createLayer(QGraphicsPixmapItem *parent,
                                 const QString &frameName,
                                 const QSize &fallbackSize,
                                 const QColor &fallbackColor,
                                 const QString &fallbackLabel,
                                 qreal zValue,
                                 const QPointF &pos)
{
    QGraphicsPixmapItem *item = new QGraphicsPixmapItem(parent);
    item->setTransformationMode(Qt::SmoothTransformation);
    item->setZValue(zValue);
    item->setPos(pos);
    applyCenteredFrame(item, frameOrFallback(frameName, fallbackSize, fallbackColor, fallbackLabel));
    return item;
}

void applyCenteredFrame(QGraphicsPixmapItem *item, const QPixmap &pixmap)
{
    if (!item || pixmap.isNull()) {
        return;
    }

    item->setPixmap(pixmap);
    item->setOffset(-pixmap.width() / 2.0,
                    -pixmap.height() / 2.0);
}

void playOnce(QObject *owner,
              QGraphicsPixmapItem *item,
              QPointer<QTimer> &timerPointer,
              const QString &animationName,
              const QString &idleFrameName)
{
    if (!owner || !item) {
        return;
    }

    stopTimer(timerPointer);

    const AnimationClip *clip = AnimationManager::instance()->animation(animationName);
    if (!clip || !clip->isValid()) {
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    QTimer *timer = new QTimer(owner);
    timer->setInterval(clip->intervalMs);
    timerPointer = timer;

    const std::shared_ptr<int> frameIndex = std::make_shared<int>(0);
    applyCenteredFrame(item, frames.at(*frameIndex));

    QObject::connect(timer, &QTimer::timeout,
                     owner,
                     [item, frames, frameIndex, timer, idleFrameName]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    SpriteFrameCache *cache = SpriteFrameCache::instance();
                    if (!idleFrameName.isEmpty() && cache->contains(idleFrameName)) {
                        applyCenteredFrame(item, cache->frame(idleFrameName));
                    }

                    timer->stop();
                    timer->deleteLater();
                    return;
                }

                applyCenteredFrame(item, frames.at(*frameIndex));
                     });

    timer->start();
}

void playRepeat(QObject *owner,
                QGraphicsPixmapItem *item,
                QPointer<QTimer> &timerPointer,
                const QString &animationName)
{
    if (!owner || !item) {
        return;
    }

    stopTimer(timerPointer);

    const AnimationClip *clip = AnimationManager::instance()->animation(animationName);
    if (!clip || !clip->isValid()) {
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    QTimer *timer = new QTimer(owner);
    timer->setInterval(clip->intervalMs);
    timerPointer = timer;

    const std::shared_ptr<int> frameIndex = std::make_shared<int>(0);
    applyCenteredFrame(item, frames.at(*frameIndex));

    QObject::connect(timer, &QTimer::timeout,
                     owner,
                     [item, frames, frameIndex]() mutable {
                *frameIndex = (*frameIndex + 1) % frames.size();
                applyCenteredFrame(item, frames.at(*frameIndex));
                     });


    timer->start();
}

void stopTimer(QPointer<QTimer> &timerPointer)
{
    if (!timerPointer) {
        return;
    }

    timerPointer->stop();
    timerPointer->deleteLater();
    timerPointer = nullptr;
}
}
