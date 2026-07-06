#include "Tower/MageTower/MageTowerLv1.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>

MageTowerLv1::MageTowerLv1(QGraphicsItem *parent)
    : BaseMageTower(parent)
{
    setTowerStats(TowerType::MageLevel1,
                  1,
                  15,
                  160.0,
                  100,
                  160,
                  2000.0);

    setupMageTowerVisual(createTowerPixmap());
}

QPixmap MageTowerLv1::createTowerPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("mage_lvl1_0001.png")) {
        const QPixmap pixmap = cache->frame("mage_lvl1_0001.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(74, 90);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(76, 62, 118)));
    painter.setPen(QPen(QColor(36, 28, 70), 3));
    painter.drawRoundedRect(QRectF(18, 44, 38, 30), 7, 7);

    painter.setBrush(QBrush(QColor(116, 96, 176)));
    painter.drawRoundedRect(QRectF(15, 24, 44, 28), 8, 8);

    painter.setBrush(QBrush(QColor(225, 215, 255)));
    painter.setPen(QPen(QColor(85, 75, 180), 2));
    painter.drawEllipse(QRectF(27, 15, 20, 20));

    painter.setPen(QPen(QColor(245, 245, 255), 3));
    painter.drawLine(QPointF(37, 18), QPointF(37, 9));
    painter.drawLine(QPointF(32, 23), QPointF(23, 20));
    painter.drawLine(QPointF(42, 23), QPointF(51, 20));

    return pixmap;
}
