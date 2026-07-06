#include "Tower/ArrowTower/ArcherTowerLv2.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>

ArcherTowerLv2::ArcherTowerLv2(QGraphicsItem *parent)
    : BaseArrowTower(parent)
{
    setTowerStats(TowerType::ArcherLevel2,
                  2,
                  12,
                  200.0,
                  170,
                  150,
                  1000.0);

    setupArrowTowerVisual(createTowerPixmap());
}

QPixmap ArcherTowerLv2::createTowerPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("archer_tower_0002.png")) {
        const QPixmap pixmap = cache->frame("archer_tower_0002.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(82, 94);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);


    painter.setBrush(QBrush(QColor(88, 58, 36)));
    painter.setPen(QPen(QColor(45, 30, 20), 3));
    painter.drawRoundedRect(QRectF(13, 60, 56, 24), 7, 7);


    painter.setBrush(QBrush(QColor(132, 88, 48)));
    painter.drawRoundedRect(QRectF(21, 32, 40, 34), 6, 6);


    painter.setBrush(QBrush(QColor(65, 118, 72)));
    painter.setPen(QPen(QColor(35, 25, 20), 3));
    painter.drawRoundedRect(QRectF(11, 18, 60, 24), 6, 6);


    painter.setBrush(QBrush(QColor(100, 150, 85)));
    painter.setPen(QPen(QColor(45, 30, 20), 2));
    painter.drawRoundedRect(QRectF(16, 12, 50, 16), 5, 5);


    painter.setPen(QPen(QColor(245, 235, 170), 3));
    painter.drawLine(QPointF(26, 28), QPointF(54, 28));
    painter.drawLine(QPointF(54, 28), QPointF(47, 23));
    painter.drawLine(QPointF(54, 28), QPointF(47, 33));

    painter.drawLine(QPointF(28, 35), QPointF(52, 35));
    painter.drawLine(QPointF(52, 35), QPointF(46, 31));
    painter.drawLine(QPointF(52, 35), QPointF(46, 39));

    return pixmap;
}
