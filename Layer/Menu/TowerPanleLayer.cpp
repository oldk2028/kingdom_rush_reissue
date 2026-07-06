#include "Layer/Menu/TowerPanleLayer.h"

#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Sprite/TowerIcon/BaseBuildIcon.h"
#include "Tower/Terrain.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QTransform>
#include <QtGlobal>

namespace
{
constexpr qreal kReferenceRangeScope = 160.0;
constexpr qreal kRangeCircleXScale = 1.25;
constexpr qreal kMenuDisplayScale = 1.0;

QPixmap scaledForMenu(const QPixmap &pixmap)
{
    if (pixmap.isNull() || qFuzzyCompare(kMenuDisplayScale, 1.0)) {
        return pixmap;
    }

    return pixmap.scaled(qRound(pixmap.width() * kMenuDisplayScale),
                         qRound(pixmap.height() * kMenuDisplayScale),
                         Qt::KeepAspectRatio,
                         Qt::SmoothTransformation);
}

QPixmap flippedPixmap(const QPixmap &pixmap, bool horizontal, bool vertical)
{
    QTransform transform;
    transform.scale(horizontal ? -1.0 : 1.0,
                    vertical ? -1.0 : 1.0);

    return pixmap.transformed(transform, Qt::SmoothTransformation);
}

QPixmap createReferenceRangeCirclePixmap(const QPixmap &quarterPixmap)
{
    if (quarterPixmap.isNull()) {
        return QPixmap();
    }

    const int quadrantWidth = qRound(quarterPixmap.width() * kRangeCircleXScale);
    const int quadrantHeight = quarterPixmap.height();

    if (quadrantWidth <= 0 || quadrantHeight <= 0) {
        return QPixmap();
    }

    const QPixmap quadrant = quarterPixmap.scaled(quadrantWidth,
                                                  quadrantHeight,
                                                  Qt::IgnoreAspectRatio,
                                                  Qt::SmoothTransformation);

    QPixmap pixmap(quadrantWidth * 2, quadrantHeight * 2);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);



    painter.drawPixmap(0, 0, quadrant);
    painter.drawPixmap(quadrantWidth, 0, flippedPixmap(quadrant, true, false));
    painter.drawPixmap(quadrantWidth, quadrantHeight, flippedPixmap(quadrant, true, true));
    painter.drawPixmap(0, quadrantHeight, flippedPixmap(quadrant, false, true));

    return pixmap;
}

QPixmap createFallbackRangeCirclePixmap()
{
    QPixmap pixmap(400, 320);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor(70, 160, 255, 150), 3));
    painter.setBrush(QBrush(QColor(100, 235, 60, 70)));
    painter.drawEllipse(QRectF(4, 4, 392, 312));

    painter.setCompositionMode(QPainter::CompositionMode_Clear);
    painter.setBrush(Qt::transparent);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QRectF(74, 64, 252, 192));

    return pixmap;
}
}

TowerPanleLayer::TowerPanleLayer(Terrain *terrain, QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_terrain(terrain),
    m_archerIcon(nullptr),
    m_barracksIcon(nullptr),
    m_mageIcon(nullptr),
    m_artilleryIcon(nullptr),
    m_selectedIcon(nullptr),
    m_rangeCircle(nullptr),
    m_tempTower(nullptr)
{
    setPixmap(createPanelPixmap());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setZValue(500);

    const QPixmap rangePixmap = createRangePixmap();

    m_rangeCircle = new QGraphicsPixmapItem(this);
    m_rangeCircle->setPixmap(rangePixmap);
    m_rangeCircle->setOffset(-rangePixmap.width() / 2.0,
                             -rangePixmap.height() / 2.0);
    m_rangeCircle->setTransformationMode(Qt::SmoothTransformation);
    m_rangeCircle->setVisible(false);
    m_rangeCircle->setZValue(-1);

    m_tempTower = new QGraphicsPixmapItem(this);
    m_tempTower->setTransformationMode(Qt::SmoothTransformation);
    m_tempTower->setVisible(false);
    m_tempTower->setZValue(10);

    addIcons();
    refreshByGold(GameManager::instance()->gold());

    connect(GameManager::instance(), &GameManager::goldChanged,
            this, &TowerPanleLayer::refreshByGold);
}

Terrain *TowerPanleLayer::terrain() const
{
    return m_terrain;
}

void TowerPanleLayer::refreshByGold(int gold)
{
    if (m_archerIcon) {
        m_archerIcon->refreshByGold(gold);
    }

    if (m_barracksIcon) {
        m_barracksIcon->refreshByGold(gold);
    }

    if (m_mageIcon) {
        m_mageIcon->refreshByGold(gold);
    }

    if (m_artilleryIcon) {
        m_artilleryIcon->refreshByGold(gold);
    }
}

void TowerPanleLayer::clearSelection()
{
    if (m_archerIcon) {
        m_archerIcon->setNotSelected();
    }

    if (m_barracksIcon) {
        m_barracksIcon->setNotSelected();
    }

    if (m_mageIcon) {
        m_mageIcon->setNotSelected();
    }

    if (m_artilleryIcon) {
        m_artilleryIcon->setNotSelected();
    }

    m_selectedIcon = nullptr;

    if (m_rangeCircle) {
        m_rangeCircle->setVisible(false);
    }

    if (m_tempTower) {
        m_tempTower->setVisible(false);
    }
}

void TowerPanleLayer::addIcons()
{
    m_archerIcon = new BaseBuildIcon(BaseBuildIcon::Archer, 70, this);
    m_barracksIcon = new BaseBuildIcon(BaseBuildIcon::Barracks, 100, this);
    m_mageIcon = new BaseBuildIcon(BaseBuildIcon::Mage, 100, this);
    m_artilleryIcon = new BaseBuildIcon(BaseBuildIcon::Artillery, 120, this);

    m_archerIcon->setScale(kMenuDisplayScale);
    m_barracksIcon->setScale(kMenuDisplayScale);
    m_mageIcon->setScale(kMenuDisplayScale);
    m_artilleryIcon->setScale(kMenuDisplayScale);

    const qreal iconX = pixmap().width() / 4.0 + 20.0 * kMenuDisplayScale;
    const qreal iconY = pixmap().height() / 4.0 + 30.0 * kMenuDisplayScale;



    m_archerIcon->setPos(-iconX, -iconY);
    m_barracksIcon->setPos(iconX, -iconY);
    m_mageIcon->setPos(-iconX, iconY);
    m_artilleryIcon->setPos(iconX, iconY);

    connect(m_archerIcon, &BaseBuildIcon::clicked,
            this, &TowerPanleLayer::onIconClicked);
    connect(m_barracksIcon, &BaseBuildIcon::clicked,
            this, &TowerPanleLayer::onIconClicked);
    connect(m_mageIcon, &BaseBuildIcon::clicked,
            this, &TowerPanleLayer::onIconClicked);
    connect(m_artilleryIcon, &BaseBuildIcon::clicked,
            this, &TowerPanleLayer::onIconClicked);

    connect(m_archerIcon, &BaseBuildIcon::hovered,
            this, &TowerPanleLayer::onIconHovered);
    connect(m_barracksIcon, &BaseBuildIcon::hovered,
            this, &TowerPanleLayer::onIconHovered);
    connect(m_mageIcon, &BaseBuildIcon::hovered,
            this, &TowerPanleLayer::onIconHovered);
    connect(m_artilleryIcon, &BaseBuildIcon::hovered,
            this, &TowerPanleLayer::onIconHovered);
}

void TowerPanleLayer::onIconClicked(BaseBuildIcon *icon)
{
    if (!icon) {
        return;
    }

    if (icon->isSelected()) {
        if (icon->isAble()) {
            emit buildRequested(m_terrain, icon->type(), icon->money());
        }
        return;
    }

    setSelectedIcon(icon);
    showPreview(icon->type());

    emit previewRequested(m_terrain, icon->type());
}

void TowerPanleLayer::onIconHovered(BaseBuildIcon *icon)
{
    if (!icon) {
        return;
    }

    emit previewRequested(m_terrain, icon->type());
}

void TowerPanleLayer::setSelectedIcon(BaseBuildIcon *icon)
{
    if (m_archerIcon) {
        m_archerIcon->setNotSelected();
    }

    if (m_barracksIcon) {
        m_barracksIcon->setNotSelected();
    }

    if (m_mageIcon) {
        m_mageIcon->setNotSelected();
    }

    if (m_artilleryIcon) {
        m_artilleryIcon->setNotSelected();
    }

    m_selectedIcon = icon;

    if (m_selectedIcon) {
        m_selectedIcon->setSelected();
    }
}

void TowerPanleLayer::showPreview(int type)
{
    const qreal scope = previewScopeForType(type);

    if (m_rangeCircle && !m_rangeCircle->pixmap().isNull()) {

        m_rangeCircle->setScale(scope / kReferenceRangeScope);
        m_rangeCircle->setVisible(true);
    }

    if (m_tempTower) {
        QPixmap pixmap = createPreviewPixmap(type);
        m_tempTower->setPixmap(pixmap);
        m_tempTower->setOffset(-pixmap.width() / 2.0,
                               -pixmap.height() / 2.0);
        m_tempTower->setPos(0, previewYOffsetForType(type));
        m_tempTower->setVisible(true);
    }
}

QPixmap TowerPanleLayer::createPanelPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("gui_ring.png")) {
        const QPixmap pixmap = cache->frame("gui_ring.png");

        if (!pixmap.isNull()) {
            return scaledForMenu(pixmap);
        }
    }

    QPixmap pixmap(190, 190);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(55, 45, 35, 210)));
    painter.setPen(QPen(QColor(240, 210, 130), 4));
    painter.drawEllipse(QRectF(8, 8, 174, 174));

    painter.setBrush(QBrush(QColor(25, 20, 18, 170)));
    painter.setPen(QPen(QColor(130, 95, 55), 2));
    painter.drawEllipse(QRectF(54, 54, 82, 82));

    return scaledForMenu(pixmap);
}

QPixmap TowerPanleLayer::createRangePixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("range_circle.png")) {
        const QPixmap quarterPixmap = cache->frame("range_circle.png");
        const QPixmap referenceCircle = createReferenceRangeCirclePixmap(quarterPixmap);

        if (!referenceCircle.isNull()) {
            return referenceCircle;
        }
    }

    return createFallbackRangeCirclePixmap();
}

QPixmap TowerPanleLayer::createPreviewPixmap(int type) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString frameName = previewFrameName(type);
    if (!frameName.isEmpty() && cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(70, 80);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor bodyColor;
    QString label;

    switch (type) {
    case BaseBuildIcon::Archer:
        bodyColor = QColor(70, 145, 70);
        label = "A";
        break;
    case BaseBuildIcon::Barracks:
        bodyColor = QColor(145, 95, 55);
        label = "B";
        break;
    case BaseBuildIcon::Mage:
        bodyColor = QColor(90, 90, 180);
        label = "M";
        break;
    case BaseBuildIcon::Artillery:
        bodyColor = QColor(160, 80, 60);
        label = "C";
        break;
    default:
        bodyColor = QColor(120, 120, 120);
        label = "?";
        break;
    }

    painter.setBrush(QBrush(QColor(85, 55, 35)));
    painter.setPen(QPen(QColor(45, 30, 20), 3));
    painter.drawRoundedRect(QRectF(14, 46, 42, 24), 6, 6);

    painter.setBrush(QBrush(bodyColor));
    painter.drawRoundedRect(QRectF(18, 20, 34, 34), 6, 6);

    painter.setPen(QPen(Qt::white, 2));
    painter.drawText(QRectF(18, 20, 34, 34), Qt::AlignCenter, label);

    return pixmap;
}

QString TowerPanleLayer::previewFrameName(int type) const
{
    switch (type) {
    case BaseBuildIcon::Archer:
        return "tower_preview_archer.png";
    case BaseBuildIcon::Barracks:
        return "tower_preview_barrack.png";
    case BaseBuildIcon::Mage:
        return "tower_preview_mage.png";
    case BaseBuildIcon::Artillery:
        return "tower_preview_artillery.png";
    default:
        return QString();
    }
}

qreal TowerPanleLayer::previewYOffsetForType(int type) const
{


    switch (type) {
    case BaseBuildIcon::Mage:
        return -10.0;
    case BaseBuildIcon::Archer:
    case BaseBuildIcon::Barracks:
    case BaseBuildIcon::Artillery:
        return -25.0;
    default:
        return -20.0;
    }
}

qreal TowerPanleLayer::previewScopeForType(int type) const
{
    switch (type) {
    case BaseBuildIcon::Archer:
        return 160.0;
    case BaseBuildIcon::Barracks:
        return 160.0;
    case BaseBuildIcon::Mage:
        return 160.0;
    case BaseBuildIcon::Artillery:
        return 160.0;
    default:
        return 120.0;
    }
}
