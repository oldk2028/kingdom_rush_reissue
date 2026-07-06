#include "Scene/GameView.h"

#include "Data/SaveManager.h"
#include "Data/SoundManager.h"
#include "Scene/SceneLayout.h"

#include <QColor>
#include <QPointF>
#include <QRectF>
#include <QStringList>
#include <QVector>
#include <QtGlobal>

GameView::GameView(QGraphicsScene *scene,
                   QGraphicsView *view,
                   QObject *parent)
    : SceneScreen(scene, view, parent)
{
}

void GameView::render()
{
    clearScene();
    ensureCommonUiSpriteSheetsLoaded();
    SoundManager::playGameTheme1();

    if (!m_scene) {
        return;
    }

    const int slot = SaveManager::instance()->currentSlot();
    const SaveSlotInfo info = SaveManager::instance()->slotInfo(slot);

    addFrameSprite(QStringLiteral("MapBackground.png"),
                   QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                   0,
                   1.0,
                   false,
                   Qt::IgnoreAspectRatio);

    drawRoads(info.unlockedLevel);

    for (const KR::WorldFlagLayout &layout : KR::campaignFlagLayouts()) {
        if (layout.level > info.unlockedLevel) {
            continue;
        }

        const int stars = SaveManager::instance()->levelStars(slot, layout.level);
        drawFlag(layout.level,
                 layout.nativePoint,
                 stars,
                 true,
                 layout.level == info.unlockedLevel,
                 KR::isCampaignLevelImplemented(layout.level));
    }

    for (const KR::WorldFlagLayout &layout : KR::campaignFlagLayouts()) {
        if (layout.level == info.unlockedLevel &&
            SaveManager::instance()->levelStars(slot, layout.level) <= 0 &&
            KR::isCampaignLevelImplemented(layout.level)) {
            const QPointF balloonCenter = KR::mapPointToScene(layout.nativePoint + QPointF(0.0, 80.0));
            addFrameSprite(QStringLiteral("mapBalloon_starthere.png"),
                           KR::centeredRect(272.0, 112.0,
                                            balloonCenter.x(), balloonCenter.y()),
                           4,
                           1.0,
                           true,
                           Qt::KeepAspectRatio);
            break;
        }
    }

    drawMapStats();

    addFrameSprite(QStringLiteral("LevelSelect_Back_0001.png"),
                   QRectF(1070, 48, 80, 78),
                   10,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addButton(QString(),
              QRectF(1048, 28, 124, 122),
              [this]() {
                  emit backToWelcome();
              },
              ButtonVisual::Transparent,
              20);
}

void GameView::drawMapStats()
{
    const SaveSlotInfo info =
        SaveManager::instance()->slotInfo(SaveManager::instance()->currentSlot());

    addFrameSprite(QStringLiteral("mapStarsContainer.png"),
                   QRectF(KR::SceneWidth - 354.0, 12.0, 344.0, 52.0),
                   8,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);


    addTextCentered(QStringLiteral("0"),
                    QRectF(KR::SceneWidth - 334.0, 20.0, 90.0, 34.0),
                    22,
                    QColor(255, 244, 210),
                    true,
                    9);

    addTextCentered(QStringLiteral("%1/%2")
                        .arg(info.totalStars)
                        .arg(SaveManager::TotalCampaignStars),
                    QRectF(KR::SceneWidth - 150.0, 20.0, 128.0, 34.0),
                    22,
                    QColor(255, 244, 210),
                    true,
                    9);
}

void GameView::drawRoads(int unlockedLevel)
{
    if (unlockedLevel <= 0) {
        return;
    }

    const QStringList roadFrames = {
        QStringLiteral("mapRoad_1to1_5_0009.png"),
        QStringLiteral("mapRoad_1_5_to2_0013.png"),
        QStringLiteral("mapRoad_2to3_0012.png"),
        QStringLiteral("mapRoad_3to4_0021.png"),
        QStringLiteral("mapRoad_4to5_0141.png"),
        QStringLiteral("mapRoad_5to6_0025.png"),
        QStringLiteral("mapRoad_6to7_0025.png"),
        QStringLiteral("mapRoad_7to8_0022.png"),
        QStringLiteral("mapRoad_8to9_0022.png"),
        QStringLiteral("mapRoad_9to10_0010.png"),
        QStringLiteral("mapRoad_10to11_0013.png"),
        QStringLiteral("mapRoad_11to12_0010.png"),
        QStringLiteral("mapRoad_12to13_0007.png"),
        QStringLiteral("mapRoad_13to14_0010.png")
    };



    const QPointF roadCenter = KR::mapPointToScene(QPointF(635.0, 500.0));
    const int count = qMin(unlockedLevel, static_cast<int>(roadFrames.size()));
    for (int i = 0; i < count; ++i) {
        addFrameSprite(roadFrames.at(i),
                       KR::centeredRect(920.0, 640.0, roadCenter.x(), roadCenter.y()),
                       2,
                       1.0,
                       true,
                       Qt::KeepAspectRatio);
    }
}

void GameView::drawFlag(int level,
                        const QPointF &nativePoint,
                        int stars,
                        bool isUnlocked,
                        bool isCurrentUnlocked,
                        bool isPlayable)
{
    if (!isUnlocked) {
        return;
    }

    const QPointF flagCenter = KR::mapPointToScene(nativePoint);
    const QRectF flagRect(flagCenter.x() - 66.0,
                          flagCenter.y() - 88.0,
                          132.0,
                          176.0);

    QString flagFrame;
    if (stars >= 5) {
        flagFrame = QStringLiteral("mapFlag_0112.png");
    } else if (stars > 0) {
        flagFrame = QStringLiteral("mapFlag_0094.png");
    } else {
        flagFrame = QStringLiteral("mapFlag_0022.png");
    }

    addFrameSprite(flagFrame, flagRect, 5, 1.0, true, Qt::KeepAspectRatio);

    if (stars >= 5) {
        addFrameSprite(QStringLiteral("mapFlag_wings_0015.png"),
                       flagRect.adjusted(-16, -10, 16, 10),
                       4,
                       1.0,
                       true,
                       Qt::KeepAspectRatio);
    }

    const QPointF starOffsets[] = {
        QPointF(-25.0, -45.0),
        QPointF(0.0, -43.0),
        QPointF(25.0, -41.0)
    };

    if (stars > 0 || isCurrentUnlocked) {
        const int shown = qMin(stars, 3);
        for (int i = 0; i < 3; ++i) {
            const QPointF center = flagCenter + starOffsets[i];
            addFrameSprite(i < shown
                               ? QStringLiteral("mapFlag_star_0018.png")
                               : QStringLiteral("mapFlag_star_0001.png"),
                           KR::centeredRect(36.0, 48.0, center.x(), center.y()),
                           6,
                           1.0,
                           true,
                           Qt::KeepAspectRatio);
        }
    }

    if (isPlayable) {
        addButton(QString(),
                  flagRect.adjusted(-18.0, -10.0, 18.0, 10.0),
                  [this, level]() {
                      emit levelSelected(level);
                  },
                  ButtonVisual::Transparent,
                  20);
    }
}
