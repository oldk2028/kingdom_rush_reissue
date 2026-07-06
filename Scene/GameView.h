#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include "Scene/SceneScreen.h"

class GameView : public SceneScreen
{
    Q_OBJECT

public:
    explicit GameView(QGraphicsScene *scene,
                      QGraphicsView *view,
                      QObject *parent = nullptr);

    void render();

signals:
    void levelSelected(int level);
    void backToWelcome();

private:
    void drawMapStats();
    void drawRoads(int unlockedLevel);
    void drawFlag(int level, const QPointF &nativePoint, int stars, bool isUnlocked, bool isCurrentUnlocked, bool isPlayable);
};

#endif
