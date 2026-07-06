#include "Tower/ArrowTower/ArcherTowerLv3.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>

ArcherTowerLv3::ArcherTowerLv3(QGraphicsItem *parent)
    : BaseArrowTower(parent)
{
    setTowerStats(TowerType::ArcherLevel3,
                  3,
                  16,
                  240.0,
                  320,
                  230,
                  1000.0);

    setupArrowTowerVisual(createTowerPixmap());
}

QPixmap ArcherTowerLv3::createTowerPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("archer_tower_0003.png")) {
        const QPixmap pixmap = cache->frame("archer_tower_0003.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(88, 100);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(78, 52, 34)));
    painter.setPen(QPen(QColor(38, 25, 18), 3));
    painter.drawRoundedRect(QRectF(12, 63, 64, 26), 7, 7);

    painter.setBrush(QBrush(QColor(142, 90, 44)));
    painter.drawRoundedRect(QRectF(22, 31, 44, 38), 7, 7);

    painter.setBrush(QBrush(QColor(46, 100, 64)));
    painter.drawRoundedRect(QRectF(8, 17, 72, 27), 7, 7);

    painter.setBrush(QBrush(QColor(111, 164, 82)));
    painter.setPen(QPen(QColor(45, 30, 20), 2));
    painter.drawRoundedRect(QRectF(15, 9, 58, 18), 5, 5);

    painter.setPen(QPen(QColor(248, 236, 168), 3));
    painter.drawLine(QPointF(24, 27), QPointF(62, 27));
    painter.drawLine(QPointF(62, 27), QPointF(54, 21));
    painter.drawLine(QPointF(62, 27), QPointF(54, 33));
    painter.drawLine(QPointF(26, 36), QPointF(60, 36));
    painter.drawLine(QPointF(60, 36), QPointF(53, 31));
    painter.drawLine(QPointF(60, 36), QPointF(53, 41));

    painter.setPen(QPen(QColor(230, 205, 92), 2));
    painter.drawLine(QPointF(44, 9), QPointF(44, 2));

    return pixmap;
}
