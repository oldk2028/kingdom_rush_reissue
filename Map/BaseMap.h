#ifndef BASE_MAP_H
#define BASE_MAP_H

#include <QObject>
#include <QPointF>
#include <QPixmap>
#include <QRectF>
#include <QSizeF>
#include <QTimer>
#include <QVector>
#include <QPointer>

class BaseMonster;
class QColor;
class QGraphicsPathItem;
class QGraphicsRectItem;
class QGraphicsScene;
class QGraphicsSimpleTextItem;
class WaveFlag;


class Terrain;
class TowerPanleLayer;
class UpdatePanleLayer;
class BaseTower;
class BaseBarracksTower;
class QGraphicsPixmapItem;
class QGraphicsItem;



struct MonsterSpawnRequest
{
    int type = -1;
    int road = 0;
    int path = 0;
};

using MonsterSpawnBatch = QVector<MonsterSpawnRequest>;
using MonsterWave = QVector<MonsterSpawnBatch>;

enum class LevelRunState
{
    Ready,
    Playing,
    Paused,
    Victory,
    Failure
};

class BaseMap : public QObject
{
    Q_OBJECT

public:
    explicit BaseMap(QGraphicsScene *scene, QObject *parent = nullptr);
    ~BaseMap() override;

    void initialize();
    void startLevel();
    void shutdown();
    void setMonsterDataDifficultyId(int difficultyId);

signals:
    void levelFinished(bool victory, int stars);
    void restartRequested();
    void exitRequested();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

    virtual int levelId() const = 0;
    virtual int startGold() const;
    virtual int startLife() const;
    int monsterDataDifficultyId() const;

    virtual QVector<QPointF> createMainPath() const = 0;
    virtual QVector<QVector<QVector<QPointF>>> createAllPaths() const;
    virtual QVector<QPointF> createWaveFlagLocations() const;
    virtual void addOrnaments();
    virtual void addTerrains() = 0;
    virtual void onWaveStarted(int waveIndex);
    virtual int initialSpawnDelayForWave(int waveIndex) const;

    void addTerrain(const QPointF &pos, int tag);
    void drawRoadPath(const QVector<QPointF> &path);
    void showMessage(const QString &message);
    bool spawnMonsterByTypeOnPath(int type, int road, int path, bool playIntroAnimation = false);

    QPointF mapToScene(const QPointF &mapPoint) const;
    QVector<QPointF> mapPathToScene(const QVector<QPointF> &mapPath) const;

protected slots:
    void spawnNextMonster();
    void onMonsterReachedGoal(BaseMonster *monster);
    void onMonsterKilled(BaseMonster *monster);
    void onMonsterSpawnRequested(int type,
                                 const QVector<QPointF> &path,
                                 bool playIntroAnimation);
    void updateGoldHud(int gold);
    void updateLifeHud(int life);
    void updateWaveHud(int wave);
    void onTerrainClicked(Terrain *terrain);
    void onBuildRequested(Terrain *terrain, int type, int money);
    void onPreviewRequested(Terrain *terrain, int type);
    void onTowerClicked(BaseTower *tower);
    void onSellRequested(BaseTower *tower);
    void onUpgradeRequested(BaseTower *tower);
    void onAdvancedUpgradeRequested(BaseTower *tower, int branch);
    void onRallyRequested(BaseTower *tower);
    void addWaves();




private:
    enum class ActiveSkill
    {
        None,
        Fireball,
        Reinforcement
    };

    void setupBackground();
    void setupPauseButton();
    void openPauseMenu();
    void closePauseMenu();
    void setPaused(bool paused);
    bool isPaused() const;
    bool pauseMenuContains(QGraphicsItem *item) const;
    QGraphicsPixmapItem *addPauseFrameItem(const QString &frameName,
                                            const QRectF &targetRect,
                                            qreal zValue,
                                            int actionType = 0,
                                            bool keepAspect = true);
    void drawPauseOptionPanel(const QPointF &center);
    QGraphicsPixmapItem *createPauseMenuButton(const QString &frameName,
                                               const QRectF &rect,
                                               int actionType);
    void resetMapTransform();
    void loadLevelSpriteSheets();
    void setupHud();
    void setupSkillHud();
    void resetSkillHud();
    void updateSkillCooldown();
    void updateSkillHud();
    void setActiveSkill(ActiveSkill skill);
    bool handleSkillButtonClick(int actionType);
    bool handleSkillPlacement(const QPointF &scenePoint);
    bool skillUiContains(const QPointF &scenePoint) const;
    void startFireballCooldown();
    void startReinforcementCooldown();
    void reduceSkillCooldowns(int milliseconds);
    void spawnFireballRain(const QPointF &scenePoint);
    void spawnReinforcements(const QPointF &scenePoint);
    void showSkillPlacementFeedback(const QPointF &scenePoint);
    void applySkillFrame(QGraphicsPixmapItem *item,
                         const QString &frameName,
                         const QRectF &targetRect);
    void addWaveProgressBars(const QVector<QPointF> &waveFlagLocations);
    void restartWaveFlags();
    void startNextWave();
    int configuredWaveCount() const;
    void onWaveFlagClicked(WaveFlag *flag);
    void loadLevelData();
    void preloadInteractiveResources();
    void closeTowerPanleLayer();
    void closeUpdatePanleLayer();
    void beginRallyPointPlacement(BaseTower *tower);
    void cancelRallyPointPlacement();
    bool handleRallyPointClick(const QPointF &scenePoint);
    bool resolveRallyPointOnRoad(const QPointF &scenePoint, QPointF *roadPoint) const;
    QPointF nearestPointOnRoad(const QPointF &scenePoint, qreal *distance = nullptr) const;
    QPointF nearestPointOnRoadInRallyRing(const QPointF &center) const;
    QVector<QPointF> rallyStandPointsOnRoad(const QPointF &rallyPoint) const;
    void initializeBarracksRoadRallyPoint(BaseBarracksTower *tower);
    void showRallyFeedback(const QPointF &scenePoint, bool valid);
    QPixmap createRallyCirclePixmap() const;
    void connectTowerSignals(BaseTower *tower);
    bool canUpgradeTower(BaseTower *tower) const;
    bool isAdvancedChoiceTower(BaseTower *tower) const;
    int advancedIconForTower(BaseTower *tower, int branch) const;
    BaseTower *createUpgradedTower(BaseTower *tower, int branch = 0) const;
    BaseMonster *createMonsterByType(int type, const QVector<QPointF> &path) const;
    QVector<QPointF> pathForSpawnRequest(const MonsterSpawnRequest &request) const;
    void spawnPrototypeMonster();
    void spawnWaveBatch();
    void checkPrototypeVictory();
    void checkLevelEnd();
    void enterVictory();
    void enterFailure();
    void stopLevelForResult();
    void stopActiveMonsters();
    int activeMonsterCount() const;
    bool isGameOver() const;

    QString towerNameForType(int type) const;


protected:
    QGraphicsScene *m_scene;
    QVector<QPointF> m_mainPath;
    QVector<QVector<QVector<QPointF>>> m_paths;
    QVector<MonsterWave> m_waveVector;
    QVector<Terrain *> m_terrains;
    QVector<WaveFlag *> m_waveFlags;

private:
    QTimer m_spawnTimer;
    QTimer m_waveCheckTimer;
    QTimer m_nextWaveFlagTimer;
    int m_spawnedCount;
    int m_spawnTargetCount;
    int m_currentWave;
    int m_currentBatch;
    int m_maxWave;
    int m_monsterDataDifficultyId;
    int m_levelStartGold;
    int m_levelStartLife;
    bool m_allWavesSpawned;
    LevelRunState m_runState;

    QGraphicsSimpleTextItem *m_goldText;
    QGraphicsSimpleTextItem *m_lifeText;
    QGraphicsSimpleTextItem *m_waveText;
    QGraphicsSimpleTextItem *m_messageText;

    QGraphicsPixmapItem *m_fireballSkillItem;
    QGraphicsPixmapItem *m_reinforcementSkillItem;
    QGraphicsPixmapItem *m_fireballCooldownItem;
    QGraphicsPixmapItem *m_reinforcementCooldownItem;
    QGraphicsRectItem *m_fireballSkillHotArea;
    QGraphicsRectItem *m_reinforcementSkillHotArea;
    QRectF m_fireballSkillRect;
    QRectF m_reinforcementSkillRect;
    ActiveSkill m_activeSkill;
    QTimer m_skillCooldownTimer;
    int m_fireballCooldownRemainingMs;
    int m_reinforcementCooldownRemainingMs;
    bool m_fireballReady;
    bool m_reinforcementReady;
    bool m_skillCooldownTimerWasActiveBeforePause;

    TowerPanleLayer *m_towerPanleLayer;
    UpdatePanleLayer *m_updatePanleLayer;
    BaseTower *m_rallyTower;
    QGraphicsPixmapItem *m_rallyCircleItem;
    bool m_usesRealBackground;
    QPointF m_mapOffset;
    QSizeF m_mapSize;

    QGraphicsRectItem *m_pauseButton;
    QGraphicsSimpleTextItem *m_pauseButtonText;
    QVector<QGraphicsItem *> m_pauseMenuItems;
    bool m_spawnTimerWasActiveBeforePause;
    bool m_waveCheckTimerWasActiveBeforePause;
    bool m_nextWaveFlagTimerWasActiveBeforePause;



};

#endif
