#include "Scene/WelcomeScene.h"

#include "Data/SaveManager.h"
#include "Data/SoundManager.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsPixmapItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QPen>
#include <QPushButton>
#include <QTimer>

WelcomeScene::WelcomeScene(QGraphicsScene *scene,
                           QGraphicsView *view,
                           QObject *parent)
    : SceneScreen(scene, view, parent)
{
}

void WelcomeScene::render()
{
    renderStartMenu();
}

void WelcomeScene::renderStartMenu()
{
    clearScene();
    ensureCommonUiSpriteSheetsLoaded();
    SoundManager::playGameTheme1();

    if (!m_scene) {
        return;
    }

    addFrameSprite(QStringLiteral("mainmenu_bg.png"),
                   QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                   0,
                   1.0,
                   false,
                   Qt::IgnoreAspectRatio);

    m_scene->addRect(QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                     QPen(Qt::NoPen),
                     QBrush(QColor(0, 0, 0, 18)))->setZValue(1);


    addFrameSprite(QStringLiteral("logo.png"),
                   KR::centeredRect(460, 360, KR::SceneWidth / 2.0, 180),
                   5,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addFrameSprite(QStringLiteral("menu_startchain_0001.png"),
                   KR::centeredRect(320, 122, KR::SceneWidth / 2.0, 680),
                   6,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addButton(QString(),
              QRectF(450, 625, 300, 110),
              [this]() {
                  renderSaveMenu();
              },
              ButtonVisual::Transparent);
}

void WelcomeScene::renderSaveMenu()
{
    clearScene();
    ensureCommonUiSpriteSheetsLoaded();
    SoundManager::playGameTheme1();

    if (!m_scene) {
        return;
    }

    addFrameSprite(QStringLiteral("mainmenu_bg.png"),
                   QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                   0,
                   1.0,
                   false,
                   Qt::IgnoreAspectRatio);

    m_scene->addRect(QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                     QPen(Qt::NoPen),
                     QBrush(QColor(0, 0, 0, 40)))->setZValue(1);

    addFrameSprite(QStringLiteral("logo.png"),
                   KR::centeredRect(280, 210, KR::SceneWidth / 2.0, 140),
                   5,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addFrameSprite(QStringLiteral("mainmenu_saveslot_bg.png"),
                   KR::centeredRect(1040, 320, KR::SceneWidth / 2.0, 470),
                   3,
                   1.0,
                   false,
                   Qt::IgnoreAspectRatio);


    const qreal cardTop = 405.0;
    const qreal cardWidth = 252.0;
    const qreal cardHeight = 152.0;
    const qreal gap = 44.0;
    const qreal startX = 120.0;

    for (int slot = 1; slot <= SaveManager::SlotCount; ++slot) {
        const qreal x = startX + (slot - 1) * (cardWidth + gap);
        drawSaveSlot(slot, QRectF(x, cardTop, cardWidth, cardHeight));
    }

    addFrameSprite(QStringLiteral("mainmenu_saveslot_close_0001.png"),
                   QRectF(520, 880, 160, 36),
                   5,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);
    addButton(QString(),
              QRectF(500, 862, 200, 72),
              [this]() {
                  renderStartMenu();
              },
              ButtonVisual::Transparent);
}

void WelcomeScene::drawSaveSlot(int slot, const QRectF &cardRect)
{
    const SaveSlotInfo info = SaveManager::instance()->slotInfo(slot);

    addFrameSprite(QStringLiteral("mainmenu_saveslot_0001.png"),
                   cardRect,
                   4,
                   1.0,
                   false,
                   Qt::IgnoreAspectRatio);

    if (info.exists) {
        addTextCentered(QStringLiteral("SLOT %1").arg(slot),
                        QRectF(cardRect.x(), cardRect.y() + 42, cardRect.width(), 34),
                        22,
                        QColor(219, 205, 139),
                        true,
                        6);

        addFrameSprite(QStringLiteral("mainmenu_saveslot_icons_0001.png"),
                       KR::centeredRect(52.0, 46.0,
                                        cardRect.x() + cardRect.width() / 4.0,
                                        cardRect.y() + cardRect.height() * 2.0 / 3.0),
                       6,
                       1.0,
                       true,
                       Qt::KeepAspectRatio);

        addTextCentered(QStringLiteral("%1/%2")
                            .arg(info.totalStars)
                            .arg(SaveManager::TotalCampaignStars),
                        QRectF(cardRect.x() + cardRect.width() * 0.43,
                               cardRect.y() + cardRect.height() * 2.0 / 3.0 - 18.0,
                               cardRect.width() * 0.48,
                               36.0),
                        23,
                        QColor(219, 205, 139),
                        true,
                        6);
    } else {
        addTextCentered(QStringLiteral("NEW GAME"),
                        QRectF(cardRect.x(), cardRect.y() + 58, cardRect.width(), 42),
                        26,
                        QColor(219, 205, 139),
                        true,
                        6);
    }

    addButton(QString(),
              QRectF(cardRect.x() + 10,
                     cardRect.y() + 8,
                     cardRect.width() - 20,
                     cardRect.height() - 16),
              [this, slot]() {
                  SaveManager::instance()->selectSlot(slot);
                  emit slotSelected(slot);
              },
              ButtonVisual::Transparent);

    if (!info.exists) {
        return;
    }

    addFrameSprite(QStringLiteral("mainmenu_saveslot_delete_0001.png"),
                   QRectF(cardRect.x() + 96, cardRect.y() + 174, 58, 58),
                   5,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addButton(QString(),
              QRectF(cardRect.x() + 92, cardRect.y() + 170, 66, 66),
              [this, slot]() {
                  SaveManager::instance()->deleteSlot(slot);
                  renderSaveMenu();
              },
              ButtonVisual::Transparent);
}
