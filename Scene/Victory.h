#ifndef VICTORY_H
#define VICTORY_H

#include "Scene/SceneScreen.h"

class Victory : public SceneScreen
{
    Q_OBJECT

public:
    explicit Victory(QGraphicsScene *scene,
                     QGraphicsView *view,
                     QObject *parent = nullptr);

    void render(int level, int difficulty, int stars);

signals:
    void continueRequested();
    void restartRequested(int level, int difficulty);

private:
    void showStars(const QPointF &badgeCenter, int stars);
    void drawActionButtons(const QPointF &badgeCenter, int level, int difficulty);
    void addImageButton(const QString &normalFrame,
                        const QString &pressedFrame,
                        const QRectF &rect,
                        std::function<void()> callback);
};

#endif
