#include "Tower/ArrowTower/ArcherTowerLv1.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>

ArcherTowerLv1::ArcherTowerLv1(QGraphicsItem *parent)
    : BaseArrowTower(parent)
{
    setTowerStats(TowerType::ArcherLevel1,
                  1,
                  8,
                  160.0,
                  70,
                  100,
                  1000.0);

    setupArrowTowerVisual(createTowerPixmap());
}

QPixmap ArcherTowerLv1::createTowerPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("archer_tower_0001.png")) {
        const QPixmap pixmap = cache->frame("archer_tower_0001.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(78, 88);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);


    painter.setBrush(QBrush(QColor(92, 62, 38)));
    painter.setPen(QPen(QColor(45, 30, 20), 3));
    painter.drawRoundedRect(QRectF(14, 54, 50, 24), 7, 7);


    painter.setBrush(QBrush(QColor(128, 86, 48)));
    painter.drawRoundedRect(QRectF(20, 30, 38, 32), 6, 6);


    painter.setBrush(QBrush(QColor(82, 132, 68)));
    painter.drawRoundedRect(QRectF(13, 18, 52, 22), 6, 6);


    painter.setPen(QPen(QColor(240, 230, 170), 3));
    painter.drawLine(QPointF(28, 28), QPointF(50, 28));
    painter.drawLine(QPointF(50, 28), QPointF(44, 23));
    painter.drawLine(QPointF(50, 28), QPointF(44, 33));

    return pixmap;
}
