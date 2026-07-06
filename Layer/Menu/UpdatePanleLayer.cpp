#include "Layer/Menu/UpdatePanleLayer.h"

#include "Data/GameManager.h"
#include "Data/SpriteFrameCache.h"
#include "Sprite/TowerIcon/BaseBuildIcon.h"
#include "Sprite/TowerIcon/SellIcon.h"
#include "Sprite/UpdateIcon.h"
#include "Tower/BaseTower.h"
#include "Tower/BarracksTower/BaseBarracksTower.h"
#include "Tower/AdvancedTower/NecromancerTower.h"
#include "Tower/AdvancedTower/MechsTower.h"

#include <QBrush>
#include <QColor>
#include <QFont>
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

UpdatePanleLayer::UpdatePanleLayer(BaseTower *tower,
                                   bool canUpgrade,
                                   int advancedIcon1,
                                   int advancedIcon2,
                                   QGraphicsItem *parent)
    : QObject(),
      QGraphicsPixmapItem(parent),
      m_tower(tower),
      m_updateIcon(nullptr),
      m_advancedIcon1(nullptr),
      m_advancedIcon2(nullptr),
      m_sellIcon(nullptr),
      m_rallyIcon(nullptr),
      m_selectedIcon(nullptr),
      m_lockIcon(nullptr),
      m_rangeCircle(nullptr),
      m_nextRangeCircle(nullptr),
      m_canUpgrade(canUpgrade),
      m_advancedIconType1(advancedIcon1),
      m_advancedIconType2(advancedIcon2)
{
    setPixmap(createPanelPixmap());
    setOffset(-pixmap().width() / 2.0, -pixmap().height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setZValue(650);

    showTowerRange();
    addIcons();

    refreshByGold(GameManager::instance()->gold());

    connect(GameManager::instance(), &GameManager::goldChanged,
            this, &UpdatePanleLayer::refreshByGold);
}

BaseTower *UpdatePanleLayer::tower() const
{
    return m_tower;
}

void UpdatePanleLayer::clearSelection()
{
    if (m_updateIcon) {
        m_updateIcon->setNotSelected();
    }

    if (m_advancedIcon1) {
        m_advancedIcon1->setNotSelected();
    }

    if (m_advancedIcon2) {
        m_advancedIcon2->setNotSelected();
    }

    if (m_sellIcon) {
        m_sellIcon->setNotSelected();
    }

    if (m_rallyIcon) {
        m_rallyIcon->setNotSelected();
    }

    m_selectedIcon = nullptr;
    hideNextTowerRange();
}

void UpdatePanleLayer::refreshByGold(int gold)
{
    if (m_updateIcon) {
        m_updateIcon->refreshByGold(gold);
    }

    if (m_advancedIcon1) {
        m_advancedIcon1->refreshByGold(gold);
    }

    if (m_advancedIcon2) {
        m_advancedIcon2->refreshByGold(gold);
    }
}

void UpdatePanleLayer::addIcons()
{
    const bool hasAdvancedChoices = m_advancedIconType1 > 0 && m_advancedIconType2 > 0;

    if (m_tower && m_canUpgrade && hasAdvancedChoices) {
        m_advancedIcon1 = new BaseBuildIcon(m_advancedIconType1,
                                            m_tower->updateMoney(),
                                            this);
        m_advancedIcon1->setScale(kMenuDisplayScale);
        m_advancedIcon1->setPos(pixmap().width() / 4.0,
                                -pixmap().height() / 4.0 - 30.0);

        m_advancedIcon2 = new BaseBuildIcon(m_advancedIconType2,
                                            m_tower->updateMoney(),
                                            this);
        m_advancedIcon2->setScale(kMenuDisplayScale);
        m_advancedIcon2->setPos(-pixmap().width() / 4.0,
                                -pixmap().height() / 4.0 - 30.0);

        connect(m_advancedIcon1, &BaseBuildIcon::clicked,
                this, &UpdatePanleLayer::onIconClicked);
        connect(m_advancedIcon2, &BaseBuildIcon::clicked,
                this, &UpdatePanleLayer::onIconClicked);
    } else if (m_tower && m_canUpgrade) {
        m_updateIcon = new UpdateIcon(m_tower->updateMoney(), this);
        m_updateIcon->setScale(kMenuDisplayScale);
        m_updateIcon->setPos(0, -pixmap().height() / 2.0);

        connect(m_updateIcon, &BaseBuildIcon::clicked,
                this, &UpdatePanleLayer::onIconClicked);
    } else {
        const QPixmap lockPixmap = createLockPixmap();

        m_lockIcon = new QGraphicsPixmapItem(this);
        m_lockIcon->setPixmap(lockPixmap);
        m_lockIcon->setOffset(-lockPixmap.width() / 2.0,
                              -lockPixmap.height() / 2.0);
        m_lockIcon->setTransformationMode(Qt::SmoothTransformation);
        m_lockIcon->setScale(kMenuDisplayScale);
        m_lockIcon->setPos(0, -pixmap().height() / 2.0);
        m_lockIcon->setZValue(4);
    }

    m_sellIcon = new SellIcon(this);
    m_sellIcon->setScale(kMenuDisplayScale);
    m_sellIcon->setPos(0, pixmap().height() / 2.0);

    connect(m_sellIcon, &BaseBuildIcon::clicked,
            this, &UpdatePanleLayer::onIconClicked);

    if (isBarracksTower()) {
        m_rallyIcon = new BaseBuildIcon(BaseBuildIcon::Rally, 0, this);
        m_rallyIcon->setPriceVisible(false);
        m_rallyIcon->refreshByGold(0);
        m_rallyIcon->setScale(kMenuDisplayScale);

        if (hasAdvancedChoices) {
            m_rallyIcon->setPos(pixmap().width() / 4.0 + 15.0,
                                pixmap().height() / 3.0 - 5.0);
        } else {
            m_rallyIcon->setPos(pixmap().width() / 4.0 + m_rallyIcon->pixmap().width() / 2.0,
                                -pixmap().height() / 3.2);
        }

        m_rallyIcon->setZValue(5);

        connect(m_rallyIcon, &BaseBuildIcon::clicked,
                this, &UpdatePanleLayer::onIconClicked);
    }
}

void UpdatePanleLayer::showNextTowerRange()
{
    if (!m_tower) {
        return;
    }

    if (m_nextRangeCircle) {
        m_nextRangeCircle->show();
        return;
    }

    const qreal nextScope = m_tower->scope() + 20.0;
    const QPixmap rangePixmap = createRangePixmap();

    m_nextRangeCircle = new QGraphicsPixmapItem(this);
    m_nextRangeCircle->setPixmap(rangePixmap);
    m_nextRangeCircle->setOffset(-rangePixmap.width() / 2.0,
                                 -rangePixmap.height() / 2.0);
    m_nextRangeCircle->setTransformationMode(Qt::SmoothTransformation);
    m_nextRangeCircle->setScale(nextScope / kReferenceRangeScope);
    m_nextRangeCircle->setZValue(-2);
}

void UpdatePanleLayer::hideNextTowerRange()
{
    if (m_nextRangeCircle) {
        m_nextRangeCircle->hide();
    }
}

void UpdatePanleLayer::showTowerRange()
{
    if (!m_tower) {
        return;
    }

    const qreal scope = m_tower->scope();
    const QPixmap rangePixmap = createRangePixmap();

    m_rangeCircle = new QGraphicsPixmapItem(this);
    m_rangeCircle->setPixmap(rangePixmap);
    m_rangeCircle->setOffset(-rangePixmap.width() / 2.0,
                             -rangePixmap.height() / 2.0);
    m_rangeCircle->setTransformationMode(Qt::SmoothTransformation);
    m_rangeCircle->setScale(scope / kReferenceRangeScope);
    m_rangeCircle->setZValue(-1);
}

void UpdatePanleLayer::onIconClicked(BaseBuildIcon *icon)
{
    if (!icon || !m_tower) {
        return;
    }

    if (icon == m_rallyIcon) {
        emit rallyRequested(m_tower);
        return;
    }

    if (icon->isSelected()) {
        if (!icon->isAble()) {
            return;
        }

        if (icon == m_updateIcon) {
            emit upgradeRequested(m_tower);
            return;
        }

        if (icon == m_advancedIcon1) {
            emit advancedUpgradeRequested(m_tower, 1);
            return;
        }

        if (icon == m_advancedIcon2) {
            emit advancedUpgradeRequested(m_tower, 2);
            return;
        }

        if (icon == m_sellIcon) {
            emit sellRequested(m_tower);
        }

        return;
    }

    clearSelection();

    m_selectedIcon = icon;
    m_selectedIcon->setSelected();

    if (icon == m_updateIcon || icon == m_advancedIcon1 || icon == m_advancedIcon2) {
        showNextTowerRange();
    } else {
        hideNextTowerRange();
    }
}

bool UpdatePanleLayer::isBarracksTower() const
{
    return dynamic_cast<BaseBarracksTower *>(m_tower) != nullptr ||
           dynamic_cast<NecromancerTower *>(m_tower) != nullptr ||
           dynamic_cast<MechsTower *>(m_tower) != nullptr;
}

QPixmap UpdatePanleLayer::createPanelPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("gui_ring.png")) {
        const QPixmap pixmap = cache->frame("gui_ring.png");

        if (!pixmap.isNull()) {
            return scaledForMenu(pixmap);
        }
    }

    QPixmap pixmap(120, 160);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(55, 45, 35, 210)));
    painter.setPen(QPen(QColor(240, 210, 130), 4));
    painter.drawEllipse(QRectF(12, 12, 96, 136));

    painter.setBrush(QBrush(QColor(25, 20, 18, 170)));
    painter.setPen(QPen(QColor(130, 95, 55), 2));
    painter.drawEllipse(QRectF(34, 48, 52, 52));

    return scaledForMenu(pixmap);
}

QPixmap UpdatePanleLayer::createRangePixmap() const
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

QPixmap UpdatePanleLayer::createLockPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("main_icons_0014.png")) {
        const QPixmap pixmap = cache->frame("main_icons_0014.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(96, 88);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(100, 100, 100)));
    painter.setPen(QPen(QColor(35, 25, 20), 3));
    painter.drawEllipse(QRectF(4, 4, 88, 80));

    painter.setPen(QPen(Qt::white, 3));
    painter.setFont(QFont("Arial", 18, QFont::Bold));
    painter.drawText(QRectF(0, 0, 96, 88), Qt::AlignCenter, "LOCK");

    return pixmap;
}
