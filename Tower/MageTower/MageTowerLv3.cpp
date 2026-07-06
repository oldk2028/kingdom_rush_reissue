#include "Tower/MageTower/MageTowerLv3.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>

MageTowerLv3::MageTowerLv3(QGraphicsItem *parent)
    : BaseMageTower(parent)
{
    setTowerStats(TowerType::MageLevel3,
                  3,
                  40,
                  250.0,
                  500,
                  230,
                  1600.0);

    setupMageTowerVisual(createTowerPixmap());
}

QPixmap MageTowerLv3::createTowerPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("mage_lvl3_0001.png")) {
        const QPixmap pixmap = cache->frame("mage_lvl3_0001.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(94, 104);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(50, 48, 118)));
    painter.setPen(QPen(QColor(28, 25, 72), 3));
    painter.drawRoundedRect(QRectF(22, 52, 50, 34), 8, 8);

    painter.setBrush(QBrush(QColor(102, 78, 184)));
    painter.drawRoundedRect(QRectF(15, 27, 64, 36), 9, 9);

    painter.setBrush(QBrush(QColor(235, 229, 255)));
    painter.setPen(QPen(QColor(72, 66, 180), 2));
    painter.drawEllipse(QRectF(31, 9, 32, 32));

    painter.setPen(QPen(QColor(252, 252, 255), 3));
    painter.drawLine(QPointF(47, 12), QPointF(47, 0));
    painter.drawLine(QPointF(37, 21), QPointF(24, 16));
    painter.drawLine(QPointF(57, 21), QPointF(70, 16));
    painter.drawLine(QPointF(38, 39), QPointF(28, 47));
    painter.drawLine(QPointF(56, 39), QPointF(66, 47));

    return pixmap;
}
