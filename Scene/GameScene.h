#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include <QObject>

class BaseMap;
class QGraphicsScene;
class QGraphicsView;

class GameScene : public QObject
{
    Q_OBJECT

public:
    explicit GameScene(QGraphicsScene *scene,
                       QGraphicsView *view,
                       QObject *parent = nullptr);
    ~GameScene() override;

    void playGame(int level, int difficulty);
    void shutdown();

signals:
    void battleResolved(bool victory, int level, int difficulty, int stars);
    void restartRequested(int level, int difficulty);
    void exitRequested();

private slots:
    void onLevelFinished(bool victory, int stars);
    void onRestartRequested();
    void onExitRequested();

private:
    BaseMap *createLevel(int level, int difficulty);

private:
    QGraphicsScene *m_scene = nullptr;
    QGraphicsView *m_view = nullptr;
    BaseMap *m_currentLevel = nullptr;
    int m_level = 0;
    int m_difficulty = 0;
};

#endif
