#include "Terrain.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QPen>
#include <QCursor>


Terrain::Terrain(int tag, QGraphicsItem *parent)
    : QObject(),
      QGraphicsPixmapItem(parent),
      m_tag(tag),
      m_hasTower(false)
{
    setPixmap(createTerrainPixmap(false));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setAcceptedMouseButtons(Qt::LeftButton);
    setAcceptHoverEvents(true);
    setCursor(QCursor(Qt::PointingHandCursor));
}

int Terrain::tag() const
{
    return m_tag;
}

bool Terrain::hasTower() const
{
    return m_hasTower;
}

void Terrain::setHasTower(bool hasTower)
{
    m_hasTower = hasTower;
}

void Terrain::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked(this);
        event->accept();
        return;
    }

    QGraphicsPixmapItem::mousePressEvent(event);
}

void Terrain::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    setPixmap(createTerrainPixmap(true));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
}

void Terrain::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    setPixmap(createTerrainPixmap(false));
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
}

QPixmap Terrain::createTerrainPixmap(bool hovered) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(QStringLiteral("build_terrain_0004.png"))) {
        QPixmap pixmap = cache->frame(QStringLiteral("build_terrain_0004.png"));

        if (!pixmap.isNull()) {
            if (hovered) {
                QPainter painter(&pixmap);
                painter.setRenderHint(QPainter::Antialiasing);
                painter.setCompositionMode(QPainter::CompositionMode_SourceAtop);
                painter.fillRect(pixmap.rect(), QColor(255, 235, 120, 70));
            }

            return pixmap;
        }
    }

    QPixmap pixmap(76, 54);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor fill = hovered ? QColor(238, 206, 118) : QColor(172, 126, 70);
    QColor border = hovered ? QColor(255, 245, 160) : QColor(92, 64, 36);

    painter.setBrush(QBrush(fill));
    painter.setPen(QPen(border, 3));
    painter.drawEllipse(QRectF(5, 8, 66, 34));

    painter.setPen(QPen(QColor(70, 48, 28), 2));
    painter.drawArc(QRectF(18, 14, 40, 20), 0, 180 * 16);

    return pixmap;
}
