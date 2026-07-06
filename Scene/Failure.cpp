#include "Scene/Failure.h"

#include "Data/SoundManager.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPen>

Failure::Failure(QGraphicsScene *scene,
                 QGraphicsView *view,
                 QObject *parent)
    : SceneScreen(scene, view, parent)
{
}

void Failure::render(int level, int difficulty)
{
    ensureCommonUiSpriteSheetsLoaded();

    if (!m_scene) {
        return;
    }

    QGraphicsRectItem *shade = m_scene->addRect(QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                                                QPen(Qt::NoPen),
                                                QBrush(QColor(0, 0, 0, 70)));
    shade->setZValue(5000);


    const QPointF center(KR::SceneWidth / 2.0, KR::SceneHeight / 2.0 - 20.0);
    drawOptionPanel(center);

    addTextCentered(QStringLiteral("DEFEAT!"),
                    QRectF(center.x() - 220.0, center.y() - 180.0, 440.0, 54.0),
                    32,
                    QColor(255, 255, 255),
                    true,
                    5003);

    addWrappedText(QStringLiteral("USE GEMS TO GET\nSPECIAL ITEMS TO BLAST\nYOUR ENEMIES!"),
                   QRectF(center.x() - 315.0, center.y() - 10.0, 330.0, 140.0),
                   24,
                   QColor(255, 255, 255),
                   true,
                   5003);

    addFrameSprite(QStringLiteral("defeat_items.png"),
                   KR::centeredRect(260, 190, center.x() + 145.0, center.y() + 45.0),
                   5003,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addImageButton(QStringLiteral("options_buttons_0003.png"),
                   QStringLiteral("options_buttons_0003.png"),
                   KR::centeredRect(170, 84, center.x() - 145.0, center.y() + 160.0),
                   [this, level, difficulty]() {
                       emit restartRequested(level, difficulty);
                   });

    addImageButton(QStringLiteral("options_buttons_0001.png"),
                   QStringLiteral("options_buttons_0001.png"),
                   KR::centeredRect(170, 84, center.x() + 145.0, center.y() + 160.0),
                   [this]() {
                       emit exitRequested();
                   });
}

void Failure::drawOptionPanel(const QPointF &center)
{

    addFrameSprite(QStringLiteral("options_chain.png"),
                   QRectF(center.x() - 235.0, center.y() - 360.0, 64.0, 190.0),
                   5001,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);
    addFrameSprite(QStringLiteral("options_chain.png"),
                   QRectF(center.x() + 171.0, center.y() - 360.0, 64.0, 190.0),
                   5001,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    for (int j = -11; j <= 11; ++j) {
        addFrameSprite(QStringLiteral("options_tileTop_center.png"),
                       KR::centeredRect(34.0, 36.0, center.x() + 32.0 * j, center.y() - 176.0),
                       5002,
                       1.0,
                       true,
                       Qt::KeepAspectRatio);
        addFrameSprite(QStringLiteral("options_tileTop_center.png"),
                       KR::centeredRect(34.0, 36.0, center.x() + 32.0 * j, center.y() + 176.0),
                       5002,
                       1.0,
                       true,
                       Qt::KeepAspectRatio);
    }

    for (int j = -42; j <= 42; ++j) {
        addFrameSprite(QStringLiteral("options_tileMid_center.png"),
                       KR::centeredRect(12.0, 118.0, center.x() + 8.5 * j, center.y() - 58.0),
                       5001,
                       1.0,
                       false,
                       Qt::IgnoreAspectRatio);
        addFrameSprite(QStringLiteral("options_tileMid_center.png"),
                       KR::centeredRect(12.0, 118.0, center.x() + 8.5 * j, center.y() + 58.0),
                       5001,
                       1.0,
                       false,
                       Qt::IgnoreAspectRatio);
    }

    addFrameSprite(QStringLiteral("options_tileMid_left.png"),
                   KR::centeredRect(42, 128, center.x() - 372.0, center.y() - 58.0),
                   5002);
    addFrameSprite(QStringLiteral("options_tileMid_left.png"),
                   KR::centeredRect(42, 128, center.x() - 372.0, center.y() + 58.0),
                   5002);
    addFrameSprite(QStringLiteral("options_tileMid_right.png"),
                   KR::centeredRect(42, 128, center.x() + 372.0, center.y() - 58.0),
                   5002);
    addFrameSprite(QStringLiteral("options_tileMid_right.png"),
                   KR::centeredRect(42, 128, center.x() + 372.0, center.y() + 58.0),
                   5002);
}

void Failure::addImageButton(const QString &normalFrame,
                             const QString &pressedFrame,
                             const QRectF &rect,
                             std::function<void()> callback)
{
    addFrameSprite(normalFrame,
                   rect,
                   5004,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addButton(QString(),
              rect.adjusted(-8, -8, 8, 8),
              [this, pressedFrame, rect, callback]() {
                  addFrameSprite(pressedFrame,
                                 rect,
                                 5004,
                                 1.0,
                                 true,
                                 Qt::KeepAspectRatio);
                  if (callback) {
                      callback();
                  }
              },
              ButtonVisual::Transparent,
              5005);
}
