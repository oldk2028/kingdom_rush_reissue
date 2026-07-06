#include "Scene/GameScene.h"

#include "Data/SoundManager.h"
#include "Map/BaseMap.h"
#include "Map/Level0.h"
#include "Map/Level1.h"
#include "Map/Level2.h"
#include "Map/Level3.h"
#include "Map/Level4.h"
#include "Map/Level5.h"
#include "Map/Level6.h"
#include "Map/Level7.h"
#include "Map/Level8.h"
#include "Map/Level9.h"
#include "Map/Level10.h"
#include "Map/Level11.h"
#include "Map/Level12.h"
#include "Map/Level13.h"

#include <QGraphicsScene>
#include <QTimer>

namespace
{
constexpr int kSingleModeMonsterDataDifficultyId = 2;
}

GameScene::GameScene(QGraphicsScene *scene,
                     QGraphicsView *view,
                     QObject *parent)
    : QObject(parent),
      m_scene(scene),
      m_view(view)
{
}

GameScene::~GameScene()
{
    shutdown();
}

void GameScene::playGame(int level, int difficulty)
{
    shutdown();

    if (!m_scene) {
        return;
    }

    m_level = level;
    Q_UNUSED(difficulty);
    m_difficulty = kSingleModeMonsterDataDifficultyId;

    if (level >= 6 && level <= 10) {
        SoundManager::playJungleBattle();
    } else {
        SoundManager::playDesertBattle();
    }
    m_scene->clear();

    m_currentLevel = createLevel(level, m_difficulty);
    if (!m_currentLevel) {
        return;
    }

    connect(m_currentLevel, &BaseMap::levelFinished,
            this, &GameScene::onLevelFinished);
    connect(m_currentLevel, &BaseMap::restartRequested,
            this, &GameScene::onRestartRequested);
    connect(m_currentLevel, &BaseMap::exitRequested,
            this, &GameScene::onExitRequested);

    m_currentLevel->initialize();
    m_currentLevel->startLevel();
}

void GameScene::shutdown()
{
    if (!m_currentLevel) {
        return;
    }

    SoundManager::stopMusic();
    SoundManager::stopBattleEffects();
    m_currentLevel->shutdown();
    delete m_currentLevel;
    m_currentLevel = nullptr;
}

void GameScene::onLevelFinished(bool victory, int stars)
{
    emit battleResolved(victory, m_level, m_difficulty, stars);
}

void GameScene::onRestartRequested()
{
    const int level = m_level;
    const int difficulty = m_difficulty;
    QTimer::singleShot(0, this, [this, level, difficulty]() {
        emit restartRequested(level, difficulty);
    });
}

void GameScene::onExitRequested()
{
    QTimer::singleShot(0, this, [this]() {
        emit exitRequested();
    });
}

BaseMap *GameScene::createLevel(int level, int difficulty)
{
    BaseMap *map = nullptr;

    switch (level) {
    case 0:
        map = new Level0(m_scene, this);
        break;
    case 1:
        map = new Level1(m_scene, this);
        break;
    case 2:
        map = new Level2(m_scene, this);
        break;
    case 3:
        map = new Level3(m_scene, this);
        break;
    case 4:
        map = new Level4(m_scene, this);
        break;
    case 5:
        map = new Level5(m_scene, this);
        break;
    case 6:
        map = new Level6(m_scene, this);
        break;
    case 7:
        map = new Level7(m_scene, this);
        break;
    case 8:
        map = new Level8(m_scene, this);
        break;
    case 9:
        map = new Level9(m_scene, this);
        break;
    case 10:
        map = new Level10(m_scene, this);
        break;
    case 11:
        map = new Level11(m_scene, this);
        break;
    case 12:
        map = new Level12(m_scene, this);
        break;
    case 13:
        map = new Level13(m_scene, this);
        break;
    default:
        return nullptr;
    }

    map->setMonsterDataDifficultyId(difficulty);
    return map;
}
