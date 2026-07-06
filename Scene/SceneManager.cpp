#include "Scene/SceneManager.h"

#include "Data/SaveManager.h"
#include "Data/SoundManager.h"
#include "Scene/ChooseDifficulty.h"
#include "Scene/Failure.h"
#include "Scene/GameScene.h"
#include "Scene/GameView.h"
#include "Scene/Victory.h"
#include "Scene/WelcomeScene.h"

SceneManager::SceneManager(QGraphicsScene *scene,
                           QGraphicsView *view,
                           QObject *parent)
    : QObject(parent),
      m_scene(scene),
      m_view(view)
{
    prepareAudioDefaults();

    m_welcomeScene = new WelcomeScene(m_scene, m_view, this);
    m_gameView = new GameView(m_scene, m_view, this);
    m_chooseDifficulty = new ChooseDifficulty(m_scene, m_view, this);
    m_victory = new Victory(m_scene, m_view, this);
    m_failure = new Failure(m_scene, m_view, this);

    connect(m_welcomeScene, &WelcomeScene::slotSelected,
            this, [this](int) { showGameView(); });

    connect(m_gameView, &GameView::levelSelected,
            this, &SceneManager::showChooseDifficulty);
    connect(m_gameView, &GameView::backToWelcome,
            this, &SceneManager::showWelcome);

    connect(m_chooseDifficulty, &ChooseDifficulty::startRequested,
            this, &SceneManager::startGame);
    connect(m_chooseDifficulty, &ChooseDifficulty::backRequested,
            this, &SceneManager::showGameView);

    connect(m_victory, &Victory::continueRequested,
            this, &SceneManager::continueToGameView);
    connect(m_victory, &Victory::restartRequested,
            this, &SceneManager::restartLevel);

    connect(m_failure, &Failure::exitRequested,
            this, &SceneManager::continueToGameView);
    connect(m_failure, &Failure::restartRequested,
            this, &SceneManager::restartLevel);
}

SceneManager::~SceneManager()
{
    stopGameScene();
}

void SceneManager::showWelcome()
{
    stopGameScene();
    if (m_welcomeScene) {
        m_welcomeScene->render();
    }
}

void SceneManager::showGameView()
{
    stopGameScene();
    if (m_gameView) {
        m_gameView->render();
    }
}

void SceneManager::showChooseDifficulty(int level)
{
    stopGameScene();
    if (m_chooseDifficulty) {
        m_chooseDifficulty->render(level);
    }
}

void SceneManager::startGame(int level, int difficulty)
{
    stopGameScene();

    m_gameScene = new GameScene(m_scene, m_view, this);
    connect(m_gameScene, &GameScene::battleResolved,
            this, &SceneManager::showResult);
    connect(m_gameScene, &GameScene::restartRequested,
            this, &SceneManager::restartLevel);
    connect(m_gameScene, &GameScene::exitRequested,
            this, &SceneManager::continueToGameView);
    m_gameScene->playGame(level, difficulty);
}

void SceneManager::showResult(bool victory, int level, int difficulty, int stars)
{
    SoundManager::stopMusic();
    SoundManager::stopBattleEffects();

    if (victory) {
        SaveManager::instance()->recordLevelResult(level, stars);
        SoundManager::playQuestCompleted();
        if (m_victory) {
            m_victory->render(level, difficulty, stars);
        }
    } else {
        SoundManager::playQuestFailed();
        if (m_failure) {
            m_failure->render(level, difficulty);
        }
    }
}

void SceneManager::continueToGameView()
{
    showGameView();
}

void SceneManager::restartLevel(int level, int difficulty)
{
    startGame(level, difficulty);
}

void SceneManager::stopGameScene()
{
    if (!m_gameScene) {
        return;
    }

    m_gameScene->shutdown();
    m_gameScene->deleteLater();
    m_gameScene = nullptr;
}

void SceneManager::prepareAudioDefaults()
{
    SoundManager::setEffectEnabled(true);
    SoundManager::setMusicEnabled(true);
    SoundManager::setEffectVolume(0.78);
    SoundManager::setMusicVolume(0.20);
    SoundManager::preloadCommonEffects();
}
