#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <QObject>

class ChooseDifficulty;
class Failure;
class GameScene;
class GameView;
class QGraphicsScene;
class QGraphicsView;
class Victory;
class WelcomeScene;

class SceneManager : public QObject
{
    Q_OBJECT

public:
    explicit SceneManager(QGraphicsScene *scene,
                          QGraphicsView *view,
                          QObject *parent = nullptr);
    ~SceneManager() override;

    void showWelcome();

private slots:
    void showGameView();
    void showChooseDifficulty(int level);
    void startGame(int level, int difficulty);
    void showResult(bool victory, int level, int difficulty, int stars);
    void continueToGameView();
    void restartLevel(int level, int difficulty);

private:
    void stopGameScene();
    void prepareAudioDefaults();

private:
    QGraphicsScene *m_scene = nullptr;
    QGraphicsView *m_view = nullptr;

    WelcomeScene *m_welcomeScene = nullptr;
    GameView *m_gameView = nullptr;
    ChooseDifficulty *m_chooseDifficulty = nullptr;
    GameScene *m_gameScene = nullptr;
    Victory *m_victory = nullptr;
    Failure *m_failure = nullptr;
};

#endif
