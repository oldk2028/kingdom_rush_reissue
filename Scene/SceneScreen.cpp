#include "Scene/SceneScreen.h"

#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QFont>
#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QPen>
#include <QPixmap>
#include <QPushButton>
#include <QTextDocument>
#include <QTextOption>
#include <QTimer>

namespace
{
void styleButton(QPushButton *button, SceneScreen::ButtonVisual visual)
{
    if (!button) {
        return;
    }

    switch (visual) {
    case SceneScreen::ButtonVisual::Panel:
        button->setStyleSheet(
            "QPushButton {"
            "  background-color: rgba(54, 38, 20, 220);"
            "  color: #fff7d4;"
            "  border: 2px solid #d7b469;"
            "  border-radius: 8px;"
            "  font: bold 18px 'Microsoft YaHei';"
            "  padding: 8px 14px;"
            "}"
            "QPushButton:hover { background-color: rgba(96, 68, 32, 235); }"
            "QPushButton:pressed { background-color: rgba(36, 26, 16, 245); }");
        break;

    case SceneScreen::ButtonVisual::Transparent:
        button->setStyleSheet(
            "QPushButton { background: transparent; color: transparent; border: none; }"
            "QPushButton:hover { background: transparent; }"
            "QPushButton:pressed { padding-top: 2px; }");
        break;

    case SceneScreen::ButtonVisual::Small:
        button->setStyleSheet(
            "QPushButton {"
            "  background-color: rgba(35, 22, 10, 215);"
            "  color: #fff7d4;"
            "  border: 1px solid #c8a660;"
            "  border-radius: 6px;"
            "  font: bold 14px 'Microsoft YaHei';"
            "  padding: 4px 10px;"
            "}"
            "QPushButton:hover { background-color: rgba(85, 58, 26, 225); }"
            "QPushButton:pressed { background-color: rgba(26, 16, 8, 238); }");
        break;
    }
}
}

namespace KR
{
QRectF centeredRect(qreal width, qreal height, qreal centerX, qreal centerY)
{
    return QRectF(centerX - width / 2.0,
                  centerY - height / 2.0,
                  width,
                  height);
}

QPointF mapPointToScene(const QPointF &nativePoint)
{
    return QPointF(nativePoint.x() * SceneWidth / MapNativeWidth,
                   (MapNativeHeight - nativePoint.y()) * SceneHeight / MapNativeHeight);
}
}

SceneScreen::SceneScreen(QGraphicsScene *scene,
                         QGraphicsView *view,
                         QObject *parent)
    : QObject(parent),
      m_scene(scene),
      m_view(view)
{
}

void SceneScreen::clearScene()
{
    if (m_scene) {
        m_scene->clear();
    }
}

void SceneScreen::ensureCommonUiSpriteSheetsLoaded()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache) {
        return;
    }

    cache->load(QStringLiteral(":/Resources/mainmenu_spritesheet_32_1-hd.plist"),
                QStringLiteral(":/Resources/mainmenu_spritesheet_32_1-hd.png"));
    cache->load(QStringLiteral(":/Resources/mainmenu_spritesheet_32_2-hd.plist"),
                QStringLiteral(":/Resources/mainmenu_spritesheet_32_2-hd.png"));
    cache->load(QStringLiteral(":/Resources/map_spritesheet_32-hd.plist"),
                QStringLiteral(":/Resources/map_spritesheet_32-hd.png"));
    cache->load(QStringLiteral(":/Resources/map_spritesheet_32_2-hd.plist"),
                QStringLiteral(":/Resources/map_spritesheet_32_2-hd.png"));
    cache->load(QStringLiteral(":/Resources/map_spritesheet_16_na-hd.plist"),
                QStringLiteral(":/Resources/map_spritesheet_16_na-hd.png"));
    cache->load(QStringLiteral(":/Resources/map_spritesheet_16_a_3-hd.plist"),
                QStringLiteral(":/Resources/map_spritesheet_16_a_3-hd.png"));
    cache->load(QStringLiteral(":/Resources/gui_menu_sprite_campaign_32-hd.plist"),
                QStringLiteral(":/Resources/gui_menu_sprite_campaign_32-hd.png"));
    cache->load(QStringLiteral(":/Resources/ingame_gui-hd.plist"),
                QStringLiteral(":/Resources/ingame_gui-hd.png"));
    cache->load(QStringLiteral(":/Resources/common_spritesheet_32-hd.plist"),
                QStringLiteral(":/Resources/common_spritesheet_32-hd.png"));
    cache->load(QStringLiteral(":/Resources/sprite_level0-hd.plist"),
                QStringLiteral(":/Resources/sprite_level0-hd.png"));
    cache->load(QStringLiteral(":/Resources/sprite_level_0_2-hd.plist"),
                QStringLiteral(":/Resources/sprite_level_0_2-hd.png"));
    cache->load(QStringLiteral(":/Resources/sprite_level1_2-hd.plist"),
                QStringLiteral(":/Resources/sprite_level1_2-hd.png"));

    cache->warmUp({
        QStringLiteral("mainmenu_bg.png"),
        QStringLiteral("logo.png"),
        QStringLiteral("menu_startchain_0001.png"),
        QStringLiteral("mainmenu_saveslot_bg.png"),
        QStringLiteral("mainmenu_saveslot_0001.png"),
        QStringLiteral("MapBackground.png"),
        QStringLiteral("LevelSelect_Bg.png"),
        QStringLiteral("LevelSelect_loupe.png"),
        QStringLiteral("thumb_stage1.png"),
        QStringLiteral("thumb_stage2.png"),
        QStringLiteral("victoryBadges_0002.png"),
        QStringLiteral("button_continue_0001.png"),
        QStringLiteral("button_restart_0001.png")
    });
}

QGraphicsPixmapItem *SceneScreen::addFrameSprite(const QString &frameName,
                                                 const QRectF &targetRect,
                                                 qreal zValue,
                                                 qreal opacity,
                                                 bool keepAspect,
                                                 Qt::AspectRatioMode aspectMode)
{
    if (!m_scene) {
        return nullptr;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache || !cache->contains(frameName)) {
        return nullptr;
    }

    const QPixmap pixmap = cache->frame(frameName);
    if (pixmap.isNull()) {
        return nullptr;
    }

    const Qt::AspectRatioMode mode = keepAspect ? aspectMode : Qt::IgnoreAspectRatio;
    const QPixmap scaled = pixmap.scaled(targetRect.size().toSize(),
                                         mode,
                                         Qt::SmoothTransformation);

    QGraphicsPixmapItem *item = m_scene->addPixmap(scaled);
    item->setTransformationMode(Qt::FastTransformation);
    item->setCacheMode(QGraphicsItem::DeviceCoordinateCache);
    item->setOpacity(opacity);
    item->setZValue(zValue);

    const qreal x = keepAspect ? targetRect.x() + (targetRect.width() - scaled.width()) / 2.0
                               : targetRect.x();
    const qreal y = keepAspect ? targetRect.y() + (targetRect.height() - scaled.height()) / 2.0
                               : targetRect.y();
    item->setPos(x, y);
    return item;
}

QGraphicsSimpleTextItem *SceneScreen::addText(const QString &text,
                                              qreal x,
                                              qreal y,
                                              int pointSize,
                                              const QColor &color,
                                              bool bold,
                                              qreal zValue)
{
    if (!m_scene) {
        return nullptr;
    }

    QGraphicsSimpleTextItem *item = m_scene->addSimpleText(text);
    item->setFont(QFont(QStringLiteral("Microsoft YaHei"),
                        pointSize,
                        bold ? QFont::Bold : QFont::Normal));
    item->setBrush(QBrush(color));
    item->setZValue(zValue);
    item->setPos(x, y);
    return item;
}

QGraphicsSimpleTextItem *SceneScreen::addTextCentered(const QString &text,
                                                      const QRectF &rect,
                                                      int pointSize,
                                                      const QColor &color,
                                                      bool bold,
                                                      qreal zValue)
{
    QGraphicsSimpleTextItem *item = addText(text,
                                            rect.x(),
                                            rect.y(),
                                            pointSize,
                                            color,
                                            bold,
                                            zValue);
    if (!item) {
        return nullptr;
    }

    const QRectF bounds = item->boundingRect();
    item->setPos(rect.x() + (rect.width() - bounds.width()) / 2.0,
                 rect.y() + (rect.height() - bounds.height()) / 2.0);
    return item;
}

QGraphicsTextItem *SceneScreen::addWrappedText(const QString &text,
                                               const QRectF &rect,
                                               int pointSize,
                                               const QColor &color,
                                               bool bold,
                                               qreal zValue)
{
    if (!m_scene) {
        return nullptr;
    }

    QGraphicsTextItem *item = m_scene->addText(text);
    item->setFont(QFont(QStringLiteral("Microsoft YaHei"),
                        pointSize,
                        bold ? QFont::Bold : QFont::Normal));
    item->setDefaultTextColor(color);
    item->setTextWidth(rect.width());
    item->document()->setDocumentMargin(0.0);

    QTextOption option = item->document()->defaultTextOption();
    option.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    item->document()->setDefaultTextOption(option);

    item->setPos(rect.topLeft());
    item->setZValue(zValue);
    return item;
}

QPushButton *SceneScreen::addButton(const QString &text,
                                    const QRectF &geometry,
                                    std::function<void()> onClicked,
                                    ButtonVisual visual,
                                    qreal zValue)
{
    if (!m_scene) {
        return nullptr;
    }

    QPushButton *button = new QPushButton(text);
    styleButton(button, visual);

    connect(button, &QPushButton::clicked, this, [this, button, onClicked]() {
        button->setEnabled(false);
        SoundManager::playClickEffect();

        QTimer::singleShot(0, this, [onClicked]() {
            if (onClicked) {
                onClicked();
            }
        });
    });

    QGraphicsProxyWidget *proxy = m_scene->addWidget(button);
    proxy->setGeometry(geometry);
    proxy->setZValue(zValue);

    return button;
}

void SceneScreen::fillWithTiledFrame(const QString &frameName,
                                     const QSizeF &tileSize,
                                     qreal zValue)
{
    for (qreal y = 0.0; y < KR::SceneHeight; y += tileSize.height()) {
        for (qreal x = 0.0; x < KR::SceneWidth; x += tileSize.width()) {
            addFrameSprite(frameName,
                           QRectF(x, y, tileSize.width(), tileSize.height()),
                           zValue,
                           1.0,
                           false,
                           Qt::IgnoreAspectRatio);
        }
    }
}
