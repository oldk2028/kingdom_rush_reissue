#include "Tower/MageTower/MageTowerLv2.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>

MageTowerLv2::MageTowerLv2(QGraphicsItem *parent)
    : BaseMageTower(parent)
{
    setTowerStats(TowerType::MageLevel2,
                  2,
                  25,
                  180.0,
                  260,
                  240,
                  1800.0);

    setupMageTowerVisual(createTowerPixmap());
}

QPixmap MageTowerLv2::createTowerPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("mage_lvl2_0001.png")) {
        const QPixmap pixmap = cache->frame("mage_lvl2_0001.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(78, 94);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(64, 57, 126)));
    painter.setPen(QPen(QColor(32, 28, 76), 3));
    painter.drawRoundedRect(QRectF(18, 45, 42, 32), 7, 7);

    painter.setBrush(QBrush(QColor(116, 90, 188)));
    painter.drawRoundedRect(QRectF(13, 23, 52, 31), 8, 8);

    painter.setBrush(QBrush(QColor(230, 220, 255)));
    painter.setPen(QPen(QColor(78, 70, 186), 2));
    painter.drawEllipse(QRectF(26, 12, 26, 26));

    painter.setPen(QPen(QColor(250, 250, 255), 3));
    painter.drawLine(QPointF(39, 15), QPointF(39, 5));
    painter.drawLine(QPointF(32, 22), QPointF(21, 18));
    painter.drawLine(QPointF(46, 22), QPointF(57, 18));

    return pixmap;
}
