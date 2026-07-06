#ifndef SCENE_SCREEN_H
#define SCENE_SCREEN_H

#include <QObject>
#include <QPointF>
#include <QRectF>
#include <QSizeF>
#include <QString>
#include <Qt>

#include <functional>

class QColor;
class QGraphicsPixmapItem;
class QGraphicsScene;
class QGraphicsSimpleTextItem;
class QGraphicsTextItem;
class QGraphicsView;
class QPushButton;

namespace KR
{
constexpr qreal SceneWidth = 1200.0;
constexpr qreal SceneHeight = 1001.0;
constexpr qreal MapNativeWidth = 1280.0;
constexpr qreal MapNativeHeight = 1020.0;
constexpr qreal LevelSelectNativeWidth = 1136.0;
constexpr qreal LevelSelectNativeHeight = 640.0;

QRectF centeredRect(qreal width, qreal height, qreal centerX, qreal centerY);
QPointF mapPointToScene(const QPointF &nativePoint);
}

class SceneScreen : public QObject
{
    Q_OBJECT

public:
    enum class ButtonVisual
    {
        Panel,
        Transparent,
        Small
    };

    explicit SceneScreen(QGraphicsScene *scene,
                         QGraphicsView *view,
                         QObject *parent = nullptr);
    ~SceneScreen() override = default;

protected:
    void clearScene();
    void ensureCommonUiSpriteSheetsLoaded();

    QGraphicsPixmapItem *addFrameSprite(const QString &frameName,
                                        const QRectF &targetRect,
                                        qreal zValue = 0.0,
                                        qreal opacity = 1.0,
                                        bool keepAspect = true,
                                        Qt::AspectRatioMode aspectMode = Qt::KeepAspectRatio);

    QGraphicsSimpleTextItem *addText(const QString &text,
                                     qreal x,
                                     qreal y,
                                     int pointSize,
                                     const QColor &color,
                                     bool bold = false,
                                     qreal zValue = 10.0);

    QGraphicsSimpleTextItem *addTextCentered(const QString &text,
                                             const QRectF &rect,
                                             int pointSize,
                                             const QColor &color,
                                             bool bold = false,
                                             qreal zValue = 10.0);

    QGraphicsTextItem *addWrappedText(const QString &text,
                                      const QRectF &rect,
                                      int pointSize,
                                      const QColor &color,
                                      bool bold = false,
                                      qreal zValue = 10.0);

    QPushButton *addButton(const QString &text,
                           const QRectF &geometry,
                           std::function<void()> onClicked,
                           ButtonVisual visual = ButtonVisual::Panel,
                           qreal zValue = 20.0);

    void fillWithTiledFrame(const QString &frameName,
                            const QSizeF &tileSize,
                            qreal zValue = 0.0);

protected:
    QGraphicsScene *m_scene = nullptr;
    QGraphicsView *m_view = nullptr;
};

#endif
