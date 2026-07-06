#include "Scene/Victory.h"

#include "Data/SoundManager.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPen>
#include <QPushButton>
#include <QTimer>
#include <QVector>
#include <QtGlobal>

Victory::Victory(QGraphicsScene *scene,
                 QGraphicsView *view,
                 QObject *parent)
    : SceneScreen(scene, view, parent)
{
}

void Victory::render(int level, int difficulty, int stars)
{
    ensureCommonUiSpriteSheetsLoaded();

    if (!m_scene) {
        return;
    }


    QGraphicsRectItem *shade = m_scene->addRect(QRectF(0, 0, KR::SceneWidth, KR::SceneHeight),
                                                QPen(Qt::NoPen),
                                                QBrush(QColor(0, 0, 0, 70)));
    shade->setZValue(5000);

    const QPointF badgeCenter(KR::SceneWidth / 2.0, KR::SceneHeight * 0.30);
    QString badgeFrame = QStringLiteral("victoryBadges_0002.png");
    if (stars == 4) {
        badgeFrame = QStringLiteral("victoryBadges_0003.png");
    } else if (stars >= 5) {
        badgeFrame = QStringLiteral("victoryBadges_0004.png");
    }

    QGraphicsPixmapItem *badge = addFrameSprite(badgeFrame,
                                                KR::centeredRect(512, 400, badgeCenter.x(), badgeCenter.y()),
                                                5001,
                                                1.0,
                                                true,
                                                Qt::KeepAspectRatio);
    showStars(badgeCenter, stars);

    const int visibleStars = qBound(0, qMin(stars, 3), 3);
    QTimer::singleShot(360 * visibleStars + 220, this, [this, badgeCenter, level, difficulty]() {
        drawActionButtons(badgeCenter, level, difficulty);
    });



}

void Victory::showStars(const QPointF &badgeCenter, int stars)
{
    const int visibleStars = qBound(0, qMin(stars, 3), 3);
    QVector<QPointF> centers;

    if (visibleStars == 1) {
        centers << QPointF(badgeCenter.x(), badgeCenter.y() + 100.0);
    } else if (visibleStars == 2) {
        centers << QPointF(badgeCenter.x() - 35.0, badgeCenter.y() + 100.0)
                << QPointF(badgeCenter.x() + 35.0, badgeCenter.y() + 100.0);
    } else if (visibleStars == 3) {
        centers << QPointF(badgeCenter.x() - 70.0, badgeCenter.y() + 100.0)
                << QPointF(badgeCenter.x(), badgeCenter.y() + 100.0)
                << QPointF(badgeCenter.x() + 70.0, badgeCenter.y() + 100.0);
    }

    for (int i = 0; i < centers.size(); ++i) {
        QGraphicsPixmapItem *star = addFrameSprite(QStringLiteral("victoryStars_star_0001.png"),
                                                   KR::centeredRect(86, 86,
                                                                    centers[i].x(), centers[i].y()),
                                                   5003,
                                                   1.0,
                                                   true,
                                                   Qt::KeepAspectRatio);
        if (!star) {
            continue;
        }

        star->setTransformOriginPoint(star->boundingRect().center());
        star->setVisible(false);

        QTimer::singleShot(260 * i + 180, this, [star]() {
            if (star) {
                star->setVisible(true);
                SoundManager::playWinStars();
            }
        });
    }
}

void Victory::drawActionButtons(const QPointF &badgeCenter, int level, int difficulty)
{

    const QRectF continueRect = KR::centeredRect(324, 122,
                                                 badgeCenter.x(), badgeCenter.y() + 240.0);
    const QRectF restartRect = KR::centeredRect(324, 122,
                                                badgeCenter.x(), badgeCenter.y() + 335.0);

    addImageButton(QStringLiteral("button_continue_0001.png"),
                   QStringLiteral("button_continue_0002.png"),
                   continueRect,
                   [this]() {
                       emit continueRequested();
                   });

    addImageButton(QStringLiteral("button_restart_0001.png"),
                   QStringLiteral("button_restart_0002.png"),
                   restartRect,
                   [this, level, difficulty]() {
                       emit restartRequested(level, difficulty);
                   });
}

void Victory::addImageButton(const QString &normalFrame,
                             const QString &pressedFrame,
                             const QRectF &rect,
                             std::function<void()> callback)
{
    QGraphicsPixmapItem *normal = addFrameSprite(normalFrame,
                                                 rect,
                                                 5004,
                                                 1.0,
                                                 true,
                                                 Qt::KeepAspectRatio);
    addButton(QString(),
              rect.adjusted(-8, -8, 8, 8),
              [this, normal, pressedFrame, rect, callback]() {
                  if (normal) {
                      normal->hide();
                  }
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
