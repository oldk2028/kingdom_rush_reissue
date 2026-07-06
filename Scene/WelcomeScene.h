#ifndef WELCOME_SCENE_H
#define WELCOME_SCENE_H

#include "Scene/SceneScreen.h"

class WelcomeScene : public SceneScreen
{
    Q_OBJECT

public:
    explicit WelcomeScene(QGraphicsScene *scene,
                          QGraphicsView *view,
                          QObject *parent = nullptr);

    void render();

signals:
    void slotSelected(int slot);

private:
    void renderStartMenu();
    void renderSaveMenu();
    void drawSaveSlot(int slot, const QRectF &cardRect);
};

#endif
