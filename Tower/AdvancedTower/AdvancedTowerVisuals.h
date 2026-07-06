#ifndef ADVANCED_TOWER_VISUALS_H
#define ADVANCED_TOWER_VISUALS_H

#include <QColor>
#include <QPointF>
#include <QPointer>
#include <QSize>
#include <QString>

class QObject;
class QGraphicsPixmapItem;
class QPixmap;
class QTimer;

namespace AdvancedTowerVisuals
{
QPixmap frameOrFallback(const QString &frameName,
                        const QSize &size,
                        const QColor &fill,
                        const QString &label);

QGraphicsPixmapItem *createLayer(QGraphicsPixmapItem *parent,
                                 const QString &frameName,
                                 const QSize &fallbackSize,
                                 const QColor &fallbackColor,
                                 const QString &fallbackLabel,
                                 qreal zValue,
                                 const QPointF &pos = QPointF());

void applyCenteredFrame(QGraphicsPixmapItem *item, const QPixmap &pixmap);

void playOnce(QObject *owner,
              QGraphicsPixmapItem *item,
              QPointer<QTimer> &timerPointer,
              const QString &animationName,
              const QString &idleFrameName = QString());

void playRepeat(QObject *owner,
                QGraphicsPixmapItem *item,
                QPointer<QTimer> &timerPointer,
                const QString &animationName);

void stopTimer(QPointer<QTimer> &timerPointer);
}

#endif
