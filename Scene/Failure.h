#ifndef FAILURE_H
#define FAILURE_H

#include "Scene/SceneScreen.h"

class Failure : public SceneScreen
{
    Q_OBJECT

public:
    explicit Failure(QGraphicsScene *scene,
                     QGraphicsView *view,
                     QObject *parent = nullptr);

    void render(int level, int difficulty);

signals:
    void exitRequested();
    void restartRequested(int level, int difficulty);

private:
    void drawOptionPanel(const QPointF &center);
    void addImageButton(const QString &normalFrame,
                        const QString &pressedFrame,
                        const QRectF &rect,
                        std::function<void()> callback);
};

#endif
