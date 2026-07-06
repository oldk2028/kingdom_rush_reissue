#include "Sprite/TowerIcon/BaseBuildIcon.h"

#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QFont>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QPen>
#include <QPolygonF>

BaseBuildIcon::BaseBuildIcon(int type, int money, QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_type(type),
    m_money(money),
    m_isAble(true),
    m_isSelected(false),
    m_priceTagItem(nullptr),
    m_priceText(nullptr),
    m_checkItem(nullptr)
{
    setAcceptedMouseButtons(Qt::LeftButton);
    setAcceptHoverEvents(true);
    setTransformationMode(Qt::SmoothTransformation);

    setPixmap(createBasePixmap());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);

    m_priceTagItem = new QGraphicsPixmapItem(this);
    m_priceTagItem->setTransformationMode(Qt::SmoothTransformation);
    m_priceTagItem->setZValue(4);

    m_priceText = new QGraphicsTextItem(QString::number(m_money), m_priceTagItem);
    m_priceText->setDefaultTextColor(QColor(255, 153, 0));
    m_priceText->setFont(QFont("Arial", 12, QFont::Bold));

    m_checkItem = new QGraphicsPixmapItem(this);
    m_checkItem->setTransformationMode(Qt::SmoothTransformation);
    m_checkItem->setZValue(5);
    m_checkItem->setVisible(false);

    updateVisual();
}

int BaseBuildIcon::type() const
{
    return m_type;
}

int BaseBuildIcon::money() const
{
    return m_money;
}

bool BaseBuildIcon::isAble() const
{
    return m_isAble;
}

bool BaseBuildIcon::isSelected() const
{
    return m_isSelected;
}

void BaseBuildIcon::setSelected()
{
    m_isSelected = true;
    updateVisual();
}

void BaseBuildIcon::setNotSelected()
{
    m_isSelected = false;
    updateVisual();
}

void BaseBuildIcon::setPriceVisible(bool visible)
{
    if (m_priceTagItem) {
        m_priceTagItem->setVisible(visible);
    }

    if (m_priceText) {
        m_priceText->setVisible(visible);
    }
}

void BaseBuildIcon::refreshByGold(int gold)
{
    m_isAble = (m_money <= 0 || gold >= m_money);
    updateVisual();
}

void BaseBuildIcon::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        SoundManager::playClickEffect();
        emit clicked(this);
        event->accept();
        return;
    }

    QGraphicsPixmapItem::mousePressEvent(event);
}

void BaseBuildIcon::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    emit hovered(this);
}

QString BaseBuildIcon::baseFrameName(bool disabled) const
{
    if (m_type == Sell) {
        return disabled ? "ico_sell_disabled_0001.png" : "ico_sell_0001.png";
    }

    if (m_type == Rally) {
        Q_UNUSED(disabled);
        return QStringLiteral("sub_icons_0001.png");
    }

    const QString prefix = disabled ? "main_icons_disabled_" : "main_icons_";
    return prefix + QString("%1.png").arg(m_type, 4, 10, QLatin1Char('0'));
}

QString BaseBuildIcon::priceTagFrameName(bool disabled) const
{
    return disabled ? "price_tag_disabled.png" : "price_tag.png";
}

QString BaseBuildIcon::checkFrameName(bool disabled) const
{
    if (m_type == Sell) {
        return "ico_sell_0002.png";
    }

    if (m_type == Rally) {
        Q_UNUSED(disabled);
        return QStringLiteral("sub_icons_0001.png");
    }

    return disabled ? "main_icons_disabled_0019.png" : "main_icons_0019.png";
}

QPixmap BaseBuildIcon::createBasePixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString frameName = baseFrameName(!m_isAble);
    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    const QString normalFrameName = baseFrameName(false);
    if (normalFrameName != frameName && cache->contains(normalFrameName)) {
        const QPixmap pixmap = cache->frame(normalFrameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return createFallbackBasePixmap();
}

QPixmap BaseBuildIcon::createPriceTagPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString frameName = priceTagFrameName(!m_isAble);
    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return createFallbackPriceTagPixmap();
}

QPixmap BaseBuildIcon::createCheckPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString frameName = checkFrameName(!m_isAble);
    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return createFallbackCheckPixmap();
}

QPixmap BaseBuildIcon::createFallbackBasePixmap() const
{
    const QSize size = (m_type == Sell || m_type == Rally) ? QSize(68, 60) : QSize(96, 88);

    QPixmap pixmap(size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor fillColor;

    switch (m_type) {
    case Archer:
        fillColor = QColor(80, 150, 70);
        break;
    case Barracks:
        fillColor = QColor(150, 100, 55);
        break;
    case Mage:
        fillColor = QColor(90, 90, 180);
        break;
    case Artillery:
        fillColor = QColor(160, 80, 60);
        break;
    case Update:
        fillColor = QColor(70, 140, 190);
        break;
    case Sell:
        fillColor = QColor(150, 70, 55);
        break;
    case Rally:
        fillColor = QColor(226, 180, 64);
        break;
    default:
        fillColor = QColor(120, 120, 120);
        break;
    }

    if (!m_isAble) {
        fillColor = QColor(120, 120, 120);
    }

    painter.setBrush(QBrush(fillColor));
    painter.setPen(QPen(QColor(35, 25, 20), 3));
    painter.drawEllipse(QRectF(4, 4, size.width() - 8, size.height() - 8));

    painter.setPen(QPen(Qt::white, 2));
    painter.setFont(QFont("Arial", 16, QFont::Bold));

    QString text;
    switch (m_type) {
    case Archer:
        text = "A";
        break;
    case Barracks:
        text = "B";
        break;
    case Mage:
        text = "M";
        break;
    case Artillery:
        text = "C";
        break;
    case Update:
        text = "UP";
        break;
    case Sell:
        text = "$";
        break;
    case Rally:
        text = "F";
        break;
    default:
        text = "?";
        break;
    }

    painter.drawText(QRectF(0, 0, size.width(), size.height()),
                     Qt::AlignCenter,
                     text);

    return pixmap;
}

QPixmap BaseBuildIcon::createFallbackPriceTagPixmap() const
{
    QPixmap pixmap(60, 40);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(m_isAble ? QColor(236, 202, 105)
                                     : QColor(140, 140, 140)));
    painter.setPen(QPen(QColor(80, 55, 25), 2));
    painter.drawRoundedRect(QRectF(4, 6, 52, 28), 6, 6);

    return pixmap;
}

QPixmap BaseBuildIcon::createFallbackCheckPixmap() const
{
    const QSize size = (m_type == Sell || m_type == Rally) ? QSize(68, 60) : QSize(96, 88);

    QPixmap pixmap(size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(m_isAble ? QColor(60, 220, 70)
                                 : QColor(120, 120, 120),
                        6,
                        Qt::SolidLine,
                        Qt::RoundCap,
                        Qt::RoundJoin));

    painter.drawLine(QPointF(size.width() * 0.32, size.height() * 0.52),
                     QPointF(size.width() * 0.45, size.height() * 0.66));
    painter.drawLine(QPointF(size.width() * 0.45, size.height() * 0.66),
                     QPointF(size.width() * 0.72, size.height() * 0.34));

    return pixmap;
}

void BaseBuildIcon::updateVisual()
{



    const QPixmap basePixmap = m_isSelected ? createCheckPixmap() : createBasePixmap();
    setPixmap(basePixmap);
    setOffset(-basePixmap.width() / 2.0, -basePixmap.height() / 2.0);

    if (m_priceTagItem) {
        const QPixmap pricePixmap = createPriceTagPixmap();
        m_priceTagItem->setPixmap(pricePixmap);
        m_priceTagItem->setOffset(-pricePixmap.width() / 2.0,
                                  -pricePixmap.height() / 2.0);
        m_priceTagItem->setPos(0.0, basePixmap.height() / 2.0 - 4.0);
    }

    if (m_priceText) {
        m_priceText->setDefaultTextColor(m_isAble
                                             ? QColor(255, 153, 0)
                                             : QColor(102, 102, 102));
        updatePriceTextPosition();
    }

    if (m_checkItem) {
        m_checkItem->setVisible(false);
    }

    setOpacity(1.0);
}

void BaseBuildIcon::updatePriceTextPosition()
{
    if (!m_priceText) {
        return;
    }

    const QRectF rect = m_priceText->boundingRect();
    m_priceText->setPos(-rect.width() / 2.0,
                        -rect.height() / 2.0 - 2.0);
}
