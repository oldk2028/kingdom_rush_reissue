#include "BaseMap.h"

#include "Bullet/Bullet.h"
#include "Bullet/FireBall.h"
#include "Data/GameManager.h"
#include "Layer/Menu/TowerPanleLayer.h"
#include "Sprite/TowerIcon/BaseBuildIcon.h"
#include "Sprite/WaveFlag.h"
#include "Sprite/EffectAnimationItem.h"
#include "Tower/BaseTower.h"
#include "Tower/Terrain.h"
#include "Tower/ArrowTower/ArcherTowerLv1.h"
#include "Tower/ArrowTower/ArcherTowerLv2.h"
#include "Tower/ArrowTower/ArcherTowerLv3.h"
#include "Tower/MageTower/MageTowerLv1.h"
#include "Tower/MageTower/MageTowerLv2.h"
#include "Tower/MageTower/MageTowerLv3.h"
#include "Tower/ArtilleryTower/ArtilleryTowerLv1.h"
#include "Tower/ArtilleryTower/ArtilleryTowerLv2.h"
#include "Tower/ArtilleryTower/ArtilleryTowerLv3.h"
#include "Tower/BarracksTower/BarracksTowerLv1.h"
#include "Tower/BarracksTower/BarracksTowerLv2.h"
#include "Tower/BarracksTower/BarracksTowerLv3.h"
#include "Tower/BarracksTower/BaseBarracksTower.h"
#include "Tower/AdvancedTower/CrossbowHunterTower.h"
#include "Tower/AdvancedTower/TotemTower.h"
#include "Tower/AdvancedTower/NecromancerTower.h"
#include "Tower/AdvancedTower/ArchMageTower.h"
#include "Tower/AdvancedTower/EarthquakeTower.h"
#include "Tower/AdvancedTower/MechsTower.h"
#include "Tower/AdvancedTower/AssassinTower.h"
#include "Tower/AdvancedTower/TemplarTower.h"
#include "Soldier/BaseSoldier.h"
#include "Soldier/ReinforceSoldier.h"

#include "Layer/Menu/UpdatePanleLayer.h"

#include "Data/SpriteFrameCache.h"
#include "Data/AnimationManager.h"
#include "Data/SoundManager.h"



#include "Monster/BaseMonster.h"
#include "Monster/BossEfreeti.h"
#include "Monster/BossCanibal.h"
#include "Monster/CanibalOffspring.h"
#include "Monster/DesertEnemy.h"
#include "Monster/Executioner.h"
#include "Monster/Efreeti.h"
#include "Monster/Fallen.h"
#include "Monster/Immortal.h"
#include "Monster/Canibal.h"
#include "Monster/Gorilla.h"
#include "Monster/Hunter.h"
#include "Monster/Priest.h"
#include "Monster/Shaman.h"
#include "Monster/Shield.h"
#include "Monster/WingRider.h"
#include "Monster/Munra.h"
#include "Monster/Raider.h"
#include "Monster/Scorpion.h"
#include "Monster/Thug.h"
#include "Monster/Tremor.h"
#include "Monster/WaspHornet.h"
#include "Monster/WaspQueen.h"
#include "Monster/Wolf.h"
#include "Monster/Blazefang.h"
#include "Monster/Broodguard.h"
#include "Monster/Elite.h"
#include "Monster/Myrmidon.h"
#include "Monster/Nightscale.h"
#include "Monster/Quetzal.h"

#include <QBrush>
#include <QColor>
#include <QFont>
#include <QGraphicsPathItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>
#include <QPushButton>
#include <QPointer>
#include <QPair>
#include <QRectF>
#include <QTransform>
#include <QStringList>
#include <QtGlobal>
#include <QtMath>
#include <QEvent>
#include <QGraphicsItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QDebug>
#include <QDomDocument>
#include <QDomElement>
#include <limits>

namespace
{
constexpr qreal kViewWidth = 1200.0;
constexpr qreal kViewHeight = 1001.0;
const QRectF kHudRect(20.0, 20.0, 238.0, 81.0);
const QPointF kHudLifeCenter(79.5, 40.0);
const QPointF kHudGoldCenter(198.5, 40.0);
const QPointF kHudWaveCenter(139.0, 80.5);
constexpr int kSkillFireballAction = 200;
constexpr int kSkillReinforcementAction = 201;
constexpr int kSkillCooldownTickMs = 100;
constexpr int kFireballCooldownMs = 50000;
constexpr int kReinforcementCooldownMs = 10000;
constexpr int kWaveCountdownMs = 20000;
constexpr qreal kSkillPortraitSize = 144.0;
constexpr int kDefaultMonsterDataDifficultyId = 2;

void centerTextAt(QGraphicsSimpleTextItem *item, const QPointF &center)
{
    if (!item) {
        return;
    }

    const QRectF bounds = item->boundingRect();
    item->setPos(center.x() - bounds.width() / 2.0,
                 center.y() - bounds.height() / 2.0);
}

qreal clampedCenteredOffset(qreal viewSize, qreal mapSize)
{
    qreal offset = viewSize / 2.0 - mapSize / 2.0;
    offset = qMin(offset, 0.0);
    offset = qMax(offset, -mapSize + viewSize);



    return qRound(offset);
}

QDomElement valueForKey(const QDomElement &dict, const QString &key)
{
    QDomElement element = dict.firstChildElement();

    while (!element.isNull()) {
        if (element.tagName() == QStringLiteral("key") && element.text() == key) {
            return element.nextSiblingElement();
        }

        element = element.nextSiblingElement();
    }

    return QDomElement();
}

QString stringForKey(const QDomElement &dict, const QString &key)
{
    const QDomElement value = valueForKey(dict, key);

    if (value.isNull()) {
        return QString();
    }

    return value.text();
}

int intForKey(const QDomElement &dict, const QString &key, int fallback = 0)
{
    bool ok = false;
    const int value = stringForKey(dict, key).toInt(&ok);

    return ok ? value : fallback;
}

QPixmap flippedPixmap(const QPixmap &pixmap, bool horizontal, bool vertical)
{
    QTransform transform;
    transform.scale(horizontal ? -1.0 : 1.0,
                    vertical ? -1.0 : 1.0);

    return pixmap.transformed(transform, Qt::FastTransformation);
}

QPixmap createReferenceFourQuadrantCirclePixmap(const QPixmap &quarterPixmap)
{
    constexpr qreal kCircleXScale = 1.25;

    if (quarterPixmap.isNull()) {
        return QPixmap();
    }

    const int quadrantWidth = qRound(quarterPixmap.width() * kCircleXScale);
    const int quadrantHeight = quarterPixmap.height();

    if (quadrantWidth <= 0 || quadrantHeight <= 0) {
        return QPixmap();
    }

    const QPixmap quadrant = quarterPixmap.scaled(quadrantWidth,
                                                  quadrantHeight,
                                                  Qt::IgnoreAspectRatio,
                                                  Qt::FastTransformation);

    QPixmap pixmap(quadrantWidth * 2, quadrantHeight * 2);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);

    painter.drawPixmap(0, 0, quadrant);
    painter.drawPixmap(quadrantWidth, 0, flippedPixmap(quadrant, true, false));
    painter.drawPixmap(quadrantWidth, quadrantHeight, flippedPixmap(quadrant, true, true));
    painter.drawPixmap(0, quadrantHeight, flippedPixmap(quadrant, false, true));

    return pixmap;
}

QPixmap createFallbackRallyCirclePixmap()
{
    QPixmap pixmap(400, 320);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor(255, 220, 80, 170), 3));
    painter.setBrush(QBrush(QColor(255, 220, 80, 45)));
    painter.drawEllipse(QRectF(4, 4, 392, 312));


    return pixmap;
}

QPixmap createRadialCooldownPixmap(const QPixmap &source,
                                      const QSize &targetSize,
                                      qreal remainingRatio)
{
    if (source.isNull() || targetSize.isEmpty() || remainingRatio <= 0.0) {
        return QPixmap();
    }

    remainingRatio = qBound<qreal>(0.0, remainingRatio, 1.0);

    QPixmap scaled = source.scaled(targetSize,
                                   Qt::KeepAspectRatio,
                                   Qt::SmoothTransformation);
    QPixmap result(targetSize);
    result.fill(Qt::transparent);

    QPainter painter(&result);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    const QRectF pieRect(0.0, 0.0,
                         targetSize.width(),
                         targetSize.height());
    const QPointF center = pieRect.center();

    QPainterPath sector;
    sector.moveTo(center);
    sector.lineTo(center.x(), pieRect.top());
    sector.arcTo(pieRect, 90.0, -360.0 * remainingRatio);
    sector.closeSubpath();

    painter.setClipPath(sector);
    painter.drawPixmap((targetSize.width() - scaled.width()) / 2,
                       (targetSize.height() - scaled.height()) / 2,
                       scaled);

    return result;
}

class PlacementFeedbackItem final : public QObject, public QGraphicsPixmapItem
{
public:
    explicit PlacementFeedbackItem(const QPixmap &pixmap,
                                   QGraphicsItem *parent = nullptr)
        : QObject(),
          QGraphicsPixmapItem(parent),
          m_step(0)
    {
        setPixmap(pixmap);
        setOffset(-pixmap.width() / 2.0,
                  -pixmap.height() / 2.0);
        setTransformationMode(Qt::SmoothTransformation);
        setZValue(900.0);

        m_timer.setInterval(50);
        connect(&m_timer, &QTimer::timeout, this, [this]() {
            ++m_step;
            setOpacity(qMax<qreal>(0.0, 1.0 - m_step / 20.0));

            if (m_step < 20) {
                return;
            }

            m_timer.stop();
            if (scene()) {
                scene()->removeItem(this);
            }
            deleteLater();
        });
    }

    void start()
    {
        m_timer.start();
    }

private:
    int m_step;
    QTimer m_timer;
};

QPointF closestPointOnSegment(const QPointF &point,
                              const QPointF &segmentStart,
                              const QPointF &segmentEnd)
{
    const QPointF segment = segmentEnd - segmentStart;
    const qreal segmentLengthSquared = QPointF::dotProduct(segment, segment);

    if (segmentLengthSquared <= 0.0001) {
        return segmentStart;
    }

    const qreal t = qBound<qreal>(0.0,
                                  QPointF::dotProduct(point - segmentStart, segment)
                                      / segmentLengthSquared,
                                  1.0);

    return segmentStart + segment * t;
}
}



BaseMap::BaseMap(QGraphicsScene *scene, QObject *parent)
    : QObject(parent),
      m_scene(scene),
      m_spawnedCount(0),
      m_spawnTargetCount(8),
      m_currentWave(-1),
      m_currentBatch(0),
      m_maxWave(0),
      m_monsterDataDifficultyId(kDefaultMonsterDataDifficultyId),
      m_levelStartGold(0),
      m_levelStartLife(0),
      m_allWavesSpawned(false),
      m_runState(LevelRunState::Ready),
      m_goldText(nullptr),
      m_lifeText(nullptr),
      m_waveText(nullptr),
      m_messageText(nullptr),
      m_fireballSkillItem(nullptr),
      m_reinforcementSkillItem(nullptr),
      m_fireballCooldownItem(nullptr),
      m_reinforcementCooldownItem(nullptr),
      m_fireballSkillHotArea(nullptr),
      m_reinforcementSkillHotArea(nullptr),
      m_fireballSkillRect(),
      m_reinforcementSkillRect(),
      m_activeSkill(ActiveSkill::None),
      m_skillCooldownTimer(),
      m_fireballCooldownRemainingMs(0),
      m_reinforcementCooldownRemainingMs(0),
      m_fireballReady(false),
      m_reinforcementReady(false),
      m_skillCooldownTimerWasActiveBeforePause(false),
      m_towerPanleLayer(nullptr),
      m_updatePanleLayer(nullptr),
      m_rallyTower(nullptr),
      m_rallyCircleItem(nullptr),
      m_usesRealBackground(false),
      m_mapOffset(0, 0),
      m_mapSize(1200, 1001),
      m_pauseButton(nullptr),
      m_pauseButtonText(nullptr),
      m_spawnTimerWasActiveBeforePause(false),
      m_waveCheckTimerWasActiveBeforePause(false),
      m_nextWaveFlagTimerWasActiveBeforePause(false)


{
    if (m_scene) {
        m_scene->installEventFilter(this);
    }
    connect(&m_spawnTimer, &QTimer::timeout, this, &BaseMap::spawnNextMonster);
    connect(&m_waveCheckTimer, &QTimer::timeout, this, &BaseMap::addWaves);
    connect(&m_skillCooldownTimer, &QTimer::timeout,
            this, &BaseMap::updateSkillCooldown);
    m_skillCooldownTimer.setInterval(kSkillCooldownTickMs);
    m_nextWaveFlagTimer.setSingleShot(true);
    connect(&m_nextWaveFlagTimer, &QTimer::timeout, this, &BaseMap::restartWaveFlags);
}

BaseMap::~BaseMap()
{
    if (m_scene) {
        m_scene->removeEventFilter(this);
    }

    shutdown();
}

bool BaseMap::eventFilter(QObject *watched, QEvent *event)
{
    if (watched != m_scene) {
        return QObject::eventFilter(watched, event);
    }

    if (event->type() != QEvent::GraphicsSceneMousePress) {
        return QObject::eventFilter(watched, event);
    }

    QGraphicsSceneMouseEvent *mouseEvent =
        static_cast<QGraphicsSceneMouseEvent *>(event);

    if (mouseEvent->button() != Qt::LeftButton) {
        return QObject::eventFilter(watched, event);
    }

    const QList<QGraphicsItem *> hitItems =
        m_scene->items(mouseEvent->scenePos());

    for (QGraphicsItem *item : hitItems) {
        const int pauseAction = item ? item->data(0).toInt() : 0;

        if (handleSkillButtonClick(pauseAction)) {
            return true;
        }

        if (pauseAction == 100) {
            SoundManager::playClickEffect();
            openPauseMenu();
            return true;
        }

        if (pauseAction == 101) {
            SoundManager::playClickEffect();
            closePauseMenu();
            setPaused(false);
            return true;
        }

        if (pauseAction == 102) {
            SoundManager::playClickEffect();
            closePauseMenu();
            emit restartRequested();
            return true;
        }

        if (pauseAction == 103) {
            SoundManager::playClickEffect();
            closePauseMenu();
            emit exitRequested();
            return true;
        }
    }

    if (isPaused()) {
        return true;
    }

    if (isGameOver()) {
        cancelRallyPointPlacement();
        return QObject::eventFilter(watched, event);
    }

    if (m_activeSkill != ActiveSkill::None) {
        handleSkillPlacement(mouseEvent->scenePos());
        return true;
    }

    if (m_rallyTower) {
        handleRallyPointClick(mouseEvent->scenePos());
        return true;
    }

    bool clickedInteractiveItem = false;

    for (QGraphicsItem *item : hitItems) {
        if (dynamic_cast<BaseBuildIcon *>(item) ||
            dynamic_cast<Terrain *>(item) ||
            dynamic_cast<BaseTower *>(item) ||
            dynamic_cast<WaveFlag *>(item) ||
            dynamic_cast<TowerPanleLayer *>(item) ||
            dynamic_cast<UpdatePanleLayer *>(item)) {
            clickedInteractiveItem = true;
            break;
        }
    }

    if (!clickedInteractiveItem) {
        closeTowerPanleLayer();
        closeUpdatePanleLayer();
    }

    return QObject::eventFilter(watched, event);
}


void BaseMap::shutdown()
{
    m_spawnTimer.stop();
    m_waveCheckTimer.stop();
    m_nextWaveFlagTimer.stop();
    m_skillCooldownTimer.stop();

    closeTowerPanleLayer();
    closeUpdatePanleLayer();
    cancelRallyPointPlacement();
    closePauseMenu();

    if (m_scene) {
        m_scene->clear();
    }


    m_terrains.clear();
    m_waveFlags.clear();
    m_paths.clear();
    m_waveVector.clear();
    m_currentWave = -1;
    m_currentBatch = 0;
    m_maxWave = 0;
    m_levelStartGold = 0;
    m_levelStartLife = 0;
    m_allWavesSpawned = false;
    m_runState = LevelRunState::Ready;

    m_goldText = nullptr;
    m_lifeText = nullptr;
    m_waveText = nullptr;
    m_messageText = nullptr;
    m_fireballSkillItem = nullptr;
    m_reinforcementSkillItem = nullptr;
    m_fireballCooldownItem = nullptr;
    m_reinforcementCooldownItem = nullptr;
    m_fireballSkillHotArea = nullptr;
    m_reinforcementSkillHotArea = nullptr;
    m_fireballSkillRect = QRectF();
    m_reinforcementSkillRect = QRectF();
    m_activeSkill = ActiveSkill::None;
    m_fireballCooldownRemainingMs = 0;
    m_reinforcementCooldownRemainingMs = 0;
    m_fireballReady = false;
    m_reinforcementReady = false;
    m_skillCooldownTimerWasActiveBeforePause = false;
    m_towerPanleLayer = nullptr;
    m_updatePanleLayer = nullptr;
    m_rallyTower = nullptr;
    m_rallyCircleItem = nullptr;
    m_pauseButton = nullptr;
    m_pauseButtonText = nullptr;
    m_pauseMenuItems.clear();
    m_spawnTimerWasActiveBeforePause = false;
    m_waveCheckTimerWasActiveBeforePause = false;
    m_nextWaveFlagTimerWasActiveBeforePause = false;
    m_usesRealBackground = false;
    m_mapOffset = QPointF(0, 0);
    m_mapSize = QSizeF(1200, 1001);

}



void BaseMap::initialize()
{
    if (!m_scene) {
        return;
    }

    m_spawnTimer.stop();
    m_waveCheckTimer.stop();
    m_nextWaveFlagTimer.stop();
    m_skillCooldownTimer.stop();

    m_scene->clear();
    m_terrains.clear();
    m_waveFlags.clear();
    m_paths.clear();
    m_waveVector.clear();
    m_towerPanleLayer = nullptr;
    m_updatePanleLayer = nullptr;
    m_rallyTower = nullptr;
    m_rallyCircleItem = nullptr;
    m_pauseButton = nullptr;
    m_pauseButtonText = nullptr;
    m_fireballSkillItem = nullptr;
    m_reinforcementSkillItem = nullptr;
    m_fireballCooldownItem = nullptr;
    m_reinforcementCooldownItem = nullptr;
    m_fireballSkillHotArea = nullptr;
    m_reinforcementSkillHotArea = nullptr;
    m_fireballSkillRect = QRectF();
    m_reinforcementSkillRect = QRectF();
    m_activeSkill = ActiveSkill::None;
    m_fireballCooldownRemainingMs = 0;
    m_reinforcementCooldownRemainingMs = 0;
    m_fireballReady = false;
    m_reinforcementReady = false;
    m_skillCooldownTimerWasActiveBeforePause = false;
    m_pauseMenuItems.clear();
    m_spawnTimerWasActiveBeforePause = false;
    m_waveCheckTimerWasActiveBeforePause = false;
    m_nextWaveFlagTimerWasActiveBeforePause = false;
    m_currentWave = -1;
    m_currentBatch = 0;
    m_allWavesSpawned = false;
    m_runState = LevelRunState::Ready;

    loadLevelData();
    GameManager::instance()->resetGame(m_levelStartGold, m_levelStartLife);



    loadLevelSpriteSheets();

    SpriteFrameCache::instance()->load(":/Resources/towers-hd.plist",
                                       ":/Resources/towers-hd.png");

    SpriteFrameCache::instance()->load(":/Resources/ingame_gui-hd.plist",
                                       ":/Resources/ingame_gui-hd.png");

    SpriteFrameCache::instance()->load(":/Resources/common_spritesheet_32-hd.plist",
                                       ":/Resources/common_spritesheet_32-hd.png");

    SpriteFrameCache::instance()->load(
        ":/Resources/gui_menu_sprite_campaign_32-hd.plist",
        ":/Resources/gui_menu_sprite_campaign_32-hd.png");

    SpriteFrameCache::instance()->load(":/Resources/common_spritesheet_16_a_2-hd.plist",
                                       ":/Resources/common_spritesheet_16_a_2-hd.png");


    SpriteFrameCache::instance()->load(":/Resources/enemies_desert-hd.plist",
                                       ":/Resources/enemies_desert-hd.png");
    SpriteFrameCache::instance()->load(":/Resources/enemies_desert_3-hd.plist",
                                       ":/Resources/enemies_desert_3-hd.png");

    if (levelId() >= 6 && levelId() <= 10) {
        SpriteFrameCache::instance()->load(":/Resources/enemies_jungle-hd.plist",
                                           ":/Resources/enemies_jungle-hd.png");
        SpriteFrameCache::instance()->load(":/Resources/enemies_jungle_2-hd.plist",
                                           ":/Resources/enemies_jungle_2-hd.png");
    }

    if (levelId() >= 11 && levelId() <= 12) {
        SpriteFrameCache::instance()->load(":/Resources/enemies_jungle-hd.plist",
                                           ":/Resources/enemies_jungle-hd.png");
        SpriteFrameCache::instance()->load(":/Resources/enemies_jungle_2-hd.plist",
                                           ":/Resources/enemies_jungle_2-hd.png");
        SpriteFrameCache::instance()->load(":/Resources/enemies_underground-hd.plist",
                                           ":/Resources/enemies_underground-hd.png");
        SpriteFrameCache::instance()->load(":/Resources/enemies_underground_2-hd.plist",
                                           ":/Resources/enemies_underground_2-hd.png");
        SpriteFrameCache::instance()->load(":/Resources/enemies_underground_3-hd.plist",
                                           ":/Resources/enemies_underground_3-hd.png");
    }

    AnimationManager::instance()->init();
    preloadInteractiveResources();

    setupBackground();

    const QVector<QVector<QVector<QPointF>>> mapPaths = createAllPaths();
    m_paths.clear();
    m_paths.reserve(mapPaths.size());

    for (const QVector<QVector<QPointF>> &roadPaths : mapPaths) {
        QVector<QVector<QPointF>> sceneRoadPaths;
        sceneRoadPaths.reserve(roadPaths.size());

        for (const QVector<QPointF> &path : roadPaths) {
            sceneRoadPaths.push_back(m_usesRealBackground ? mapPathToScene(path) : path);
        }

        m_paths.push_back(sceneRoadPaths);
    }

    if (!m_paths.isEmpty() && !m_paths.first().isEmpty()) {
        m_mainPath = m_paths.first().first();
    } else {
        const QVector<QPointF> mapPath = createMainPath();
        m_mainPath = m_usesRealBackground ? mapPathToScene(mapPath) : mapPath;
    }

    if (!m_usesRealBackground) {
        drawRoadPath(m_mainPath);
    }

    addOrnaments();
    addTerrains();
    addWaveProgressBars(createWaveFlagLocations());
    setupHud();
    setupSkillHud();
    setupPauseButton();
}

void BaseMap::startLevel()
{
    m_spawnTimer.stop();
    m_waveCheckTimer.stop();
    m_nextWaveFlagTimer.stop();
    m_skillCooldownTimer.stop();

    m_spawnedCount = 0;
    m_currentWave = -1;
    m_currentBatch = 0;
    m_allWavesSpawned = false;
    m_runState = LevelRunState::Playing;
    setActiveSkill(ActiveSkill::None);
    m_fireballReady = true;
    m_reinforcementReady = true;
    m_fireballCooldownRemainingMs = 0;
    m_reinforcementCooldownRemainingMs = 0;
    updateSkillHud();

    if (m_waveVector.isEmpty()) {
        GameManager::instance()->setWave(1);
        m_spawnTimer.start(1200);
        return;
    }

    GameManager::instance()->setWave(0);
    restartWaveFlags();
    m_waveCheckTimer.start(500);
}

int BaseMap::configuredWaveCount() const
{
    if (m_waveVector.isEmpty()) {
        return 0;
    }

    if (m_maxWave > 0) {
        return qMin(m_maxWave, m_waveVector.size());
    }

    return m_waveVector.size();
}

QVector<QPointF> BaseMap::createWaveFlagLocations() const
{
    if (!m_paths.isEmpty()) {
        QVector<QPointF> locations;
        locations.reserve(m_paths.size());

        for (const QVector<QVector<QPointF>> &roadPaths : m_paths) {
            if (!roadPaths.isEmpty() && !roadPaths.first().isEmpty()) {
                locations.push_back(roadPaths.first().first());
            }
        }

        if (!locations.isEmpty()) {
            return locations;
        }
    }

    if (!m_mainPath.isEmpty()) {
        return {m_mainPath.first()};
    }

    return {};
}

void BaseMap::addWaveProgressBars(const QVector<QPointF> &waveFlagLocations)
{
    if (!m_scene) {
        return;
    }

    for (const QPointF &location : waveFlagLocations) {
        WaveFlag *waveFlag = new WaveFlag();
        waveFlag->setPos(location);
        waveFlag->setZValue(750);

        connect(waveFlag, &WaveFlag::clicked,
                this, &BaseMap::onWaveFlagClicked);

        m_scene->addItem(waveFlag);
        m_waveFlags.push_back(waveFlag);
    }
}

void BaseMap::restartWaveFlags()
{
    if (isGameOver() || m_runState != LevelRunState::Playing) {
        return;
    }

    if (m_waveFlags.isEmpty()) {
        startNextWave();
        return;
    }

    for (WaveFlag *waveFlag : m_waveFlags) {
        if (waveFlag) {
            waveFlag->restartWaveFlag();
        }
    }

    showMessage("Next wave ready. Click a flag twice to call it early.");
}

void BaseMap::onWaveFlagClicked(WaveFlag *flag)
{
    if (isGameOver() || m_runState != LevelRunState::Playing) {
        return;
    }

    if (!flag || !flag->isShown()) {
        return;
    }

    if (flag->isSelected()) {
        const qreal remainingRatio = qBound<qreal>(
            0.0,
            (100.0 - flag->wavePercentage()) / 100.0,
            1.0);
        const int cooldownReductionMs = qRound(kWaveCountdownMs * remainingRatio);
        const int goldReward = cooldownReductionMs > 0
                                   ? qCeil(cooldownReductionMs / 1000.0)
                                   : 0;

        if (goldReward > 0) {
            GameManager::instance()->addGold(goldReward);
        }
        reduceSkillCooldowns(cooldownReductionMs);

        for (WaveFlag *waveFlag : m_waveFlags) {
            if (waveFlag) {
                waveFlag->stopRespiration();
            }
        }

        if (cooldownReductionMs > 0) {
            showMessage(QString("Incoming wave called early. +%1 gold, skill cooldown -%2 s.")
                            .arg(goldReward)
                            .arg(cooldownReductionMs / 1000.0, 0, 'f', 1));
        } else {
            showMessage("Incoming wave called early.");
        }
        return;
    }

    for (WaveFlag *waveFlag : m_waveFlags) {
        if (waveFlag) {
            waveFlag->setSelected(true);
        }
    }

    showMessage("Click the wave flag again to call the wave early.");
}

void BaseMap::addWaves()
{
    if (isGameOver() || m_runState != LevelRunState::Playing) {
        return;
    }

    bool newWave = false;

    for (WaveFlag *waveFlag : m_waveFlags) {
        if (waveFlag && waveFlag->wavePercentage() >= 100.0) {
            newWave = true;
            break;
        }
    }

    if (!newWave) {
        return;
    }

    startNextWave();
}

void BaseMap::startNextWave()
{
    if (isGameOver() || m_runState != LevelRunState::Playing) {
        return;
    }

    const int waveCount = configuredWaveCount();

    if (waveCount <= 0 || m_currentWave + 1 >= waveCount) {
        return;
    }

    m_nextWaveFlagTimer.stop();

    for (WaveFlag *waveFlag : m_waveFlags) {
        if (waveFlag) {
            waveFlag->resetAfterWaveStarted();
        }
    }

    ++m_currentWave;
    m_currentBatch = 0;

    GameManager::instance()->setWave(m_currentWave + 1);
    SoundManager::playIncomingWave();
    showMessage(QString("Incoming wave %1/%2.").arg(m_currentWave + 1).arg(waveCount));

    onWaveStarted(m_currentWave);
    m_spawnTimer.start(qMax(1, initialSpawnDelayForWave(m_currentWave)));
}

int BaseMap::startGold() const
{
    return 500;
}

int BaseMap::startLife() const
{
    return 20;
}

void BaseMap::setMonsterDataDifficultyId(int difficultyId)
{
    m_monsterDataDifficultyId = qBound(0, difficultyId, 2);
}

int BaseMap::monsterDataDifficultyId() const
{
    return m_monsterDataDifficultyId;
}

QVector<QVector<QVector<QPointF>>> BaseMap::createAllPaths() const
{
    return {{{createMainPath()}}};
}

void BaseMap::loadLevelData()
{
    m_levelStartGold = startGold();
    m_levelStartLife = startLife();
    m_maxWave = 0;
    m_waveVector.clear();

QFile file;
const QVector<int> candidateDifficultyIds = {
    monsterDataDifficultyId(),
    2,
    1,
    0
};

QStringList triedFiles;
int chosenDifficultyId = -1;

for (int difficultyId : candidateDifficultyIds) {
    if (difficultyId < 0 || triedFiles.contains(QString::number(difficultyId))) {
        continue;
    }

    triedFiles.push_back(QString::number(difficultyId));

    const QString fileName = QStringLiteral(":/Resources/level%1_%2_monsters.plist")
                                 .arg(levelId())
                                 .arg(difficultyId);
    file.setFileName(fileName);

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        chosenDifficultyId = difficultyId;
        break;
    }
}

if (!file.isOpen()) {
    qWarning() << "BaseMap: failed to open monster wave plist for level"
               << levelId()
               << "requested difficulty"
               << monsterDataDifficultyId();
    return;
}

if (chosenDifficultyId != monsterDataDifficultyId()) {
    qWarning() << "BaseMap: using fallback monster wave plist"
               << file.fileName();
}

QDomDocument document;
    QString errorMessage;
    int errorLine = 0;
    int errorColumn = 0;

    if (!document.setContent(&file, &errorMessage, &errorLine, &errorColumn)) {
        qWarning() << "BaseMap: failed to parse monster wave plist"
                   << errorMessage
                   << "line" << errorLine
                   << "column" << errorColumn;
        return;
    }

    const QDomElement rootDict =
        document.documentElement().firstChildElement(QStringLiteral("dict"));

    const QDomElement dataArray = valueForKey(rootDict, QStringLiteral("data"));
    const QDomElement dataDict = dataArray.firstChildElement(QStringLiteral("dict"));

    if (!dataDict.isNull()) {
        m_levelStartGold = intForKey(dataDict, QStringLiteral("gold"), m_levelStartGold);
        m_levelStartLife = intForKey(dataDict, QStringLiteral("life"), m_levelStartLife);
        m_maxWave = intForKey(dataDict, QStringLiteral("wave"), m_maxWave);
    }

    const QDomElement monstersArray = valueForKey(rootDict, QStringLiteral("monsters"));

    for (QDomElement waveElement = monstersArray.firstChildElement(QStringLiteral("array"));
         !waveElement.isNull();
         waveElement = waveElement.nextSiblingElement(QStringLiteral("array"))) {
        MonsterWave wave;

        for (QDomElement batchElement = waveElement.firstChildElement(QStringLiteral("array"));
             !batchElement.isNull();
             batchElement = batchElement.nextSiblingElement(QStringLiteral("array"))) {
            MonsterSpawnBatch batch;

            for (QDomElement monsterDict = batchElement.firstChildElement(QStringLiteral("dict"));
                 !monsterDict.isNull();
                 monsterDict = monsterDict.nextSiblingElement(QStringLiteral("dict"))) {
                MonsterSpawnRequest request;
                request.type = intForKey(monsterDict, QStringLiteral("type"), -1);
                request.road = intForKey(monsterDict, QStringLiteral("road"), 0);
                request.path = intForKey(monsterDict, QStringLiteral("path"), 0);
                batch.push_back(request);
            }

            wave.push_back(batch);
        }

        m_waveVector.push_back(wave);
    }

    if (m_maxWave <= 0) {
        m_maxWave = m_waveVector.size();
    }
}

void BaseMap::loadLevelSpriteSheets()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString stageSheetName = levelId() == 0
                                      ? QStringLiteral("sprite_level_0_2-hd")
                                      : QStringLiteral("sprite_level%1_2-hd").arg(levelId());

    cache->load(QStringLiteral(":/Resources/%1.plist").arg(stageSheetName),
                QStringLiteral(":/Resources/%1.png").arg(stageSheetName));

    const QString ornamentSheetName =
        QStringLiteral("sprite_level%1-hd").arg(levelId());
    const QString ornamentPlist = QStringLiteral(":/Resources/%1.plist").arg(ornamentSheetName);
    const QString ornamentTexture = QStringLiteral(":/Resources/%1.png").arg(ornamentSheetName);

    if (QFile::exists(ornamentPlist) && QFile::exists(ornamentTexture)) {
        cache->load(ornamentPlist, ornamentTexture);
    }

    const QString extraSheetName =
        QStringLiteral("sprite_level%1_3-hd").arg(levelId());
    const QString extraPlist = QStringLiteral(":/Resources/%1.plist").arg(extraSheetName);
    const QString extraTexture = QStringLiteral(":/Resources/%1.png").arg(extraSheetName);

    if (QFile::exists(extraPlist) && QFile::exists(extraTexture)) {
        cache->load(extraPlist, extraTexture);
    }
}

void BaseMap::preloadInteractiveResources()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    QStringList frames = {
        QStringLiteral("Stage_%1.png").arg(levelId() + 1),
        QStringLiteral("gui_ring.png"),
        QStringLiteral("range_circle.png"),
        QStringLiteral("main_icons_0001.png"),
        QStringLiteral("main_icons_0002.png"),
        QStringLiteral("main_icons_0003.png"),
        QStringLiteral("main_icons_0004.png"),
        QStringLiteral("main_icons_0014.png"),
        QStringLiteral("main_icons_0019.png"),
        QStringLiteral("main_icons_0020.png"),
        QStringLiteral("price_tag.png"),
        QStringLiteral("sub_icons_0001.png"),
        QStringLiteral("rally_circle.png"),
        QStringLiteral("error_feedback_0001.png"),
        QStringLiteral("power_portrait_fireball_0001.png"),
        QStringLiteral("power_portrait_fireball_0002.png"),
        QStringLiteral("power_portrait_reinforcement_0001.png"),
        QStringLiteral("power_portrait_reinforcement_0002.png"),
        QStringLiteral("power_loading.png"),
        QStringLiteral("confirm_feedback_layer2_0001.png"),
        QStringLiteral("reinforce_C0_0001.png"),
        QStringLiteral("reinforce_B0_0001.png"),
        QStringLiteral("waveFlag_0001.png"),
        QStringLiteral("waveFlag_0003.png"),
        QStringLiteral("waveFlag_selected.png"),
        QStringLiteral("build_terrain_0004.png"),
        QStringLiteral("build_terrain_0005.png"),
        QStringLiteral("build_terrain_0006.png"),
        QStringLiteral("archer_tower_0001.png"),
        QStringLiteral("archer_tower_0002.png"),
        QStringLiteral("archer_tower_0003.png"),
        QStringLiteral("mage_lvl1_0001.png"),
        QStringLiteral("mage_lvl2_0001.png"),
        QStringLiteral("mage_lvl3_0001.png"),
        QStringLiteral("mage_shooter_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer1_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer2_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer3_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer4_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer5_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer6_0001.png"),
        QStringLiteral("tower_artillery_lvl1_layer7_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer1_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer2_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer3_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer4_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer5_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer6_0001.png"),
        QStringLiteral("tower_artillery_lvl2_layer7_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer1_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer2_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer3_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer4_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer5_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer6_0001.png"),
        QStringLiteral("tower_artillery_lvl3_layer7_0001.png"),
        QStringLiteral("tower_barracks_lvl1_layer1_0001.png"),
        QStringLiteral("tower_barracks_lvl1_layer2_0001.png"),
        QStringLiteral("tower_barracks_lvl2_layer1_0001.png"),
        QStringLiteral("tower_barracks_lvl2_layer2_0001.png"),
        QStringLiteral("tower_barracks_lvl3_layer1_0001.png"),
        QStringLiteral("tower_barracks_lvl3_layer2_0001.png"),
        QStringLiteral("terrain_barrack_0004.png"),
        QStringLiteral("tower_constructing_0001.png"),
        QStringLiteral("tower_constructing_0002.png"),
        QStringLiteral("tower_constructing_0003.png"),
        QStringLiteral("tower_constructing_0004.png"),
        QStringLiteral("buildbar.png"),
        QStringLiteral("buildbar_bg.png"),
        QStringLiteral("arrow.png"),
        QStringLiteral("decal_arrow.png"),
        QStringLiteral("magebolt_0001.png"),
        QStringLiteral("desertThug_0001.png"),
        QStringLiteral("desertRaider_0001.png"),
        QStringLiteral("desertWolf_0001.png"),
        QStringLiteral("desertImmortal_0001.png"),
        QStringLiteral("fallen_0001.png"),
        QStringLiteral("wasp_hornet_0001.png"),
        QStringLiteral("scorpion_0001.png"),
        QStringLiteral("desertExecutioner_0001.png")
    };

    for (int i = 1; i <= 15; ++i) {
        frames.append(QStringLiteral("fireball_explosion_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    for (int i = 1; i <= 5; ++i) {
        frames.append(QStringLiteral("fireball_proyectile_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    for (int i = 1; i <= 4; ++i) {
        frames.append(QStringLiteral("fireball_particle_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    for (int i = 1; i <= 10; ++i) {
        frames.append(QStringLiteral("effect_buildSmoke_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    for (int i = 1; i <= 11; ++i) {
        frames.append(QStringLiteral("effect_sellSmoke_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    for (int i = 1; i <= 17; ++i) {
        frames.append(QStringLiteral("explosion_air_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    for (int i = 1; i <= 30; ++i) {
        frames.append(QStringLiteral("rally_feedback_%1.png")
                          .arg(i, 4, 10, QLatin1Char('0')));
    }

    cache->warmUp(frames);
    SoundManager::preloadCommonEffects();
}

void BaseMap::setupBackground()
{
    m_usesRealBackground = false;
    resetMapTransform();

    const QString stageFrameName =
        QStringLiteral("Stage_%1.png").arg(levelId() + 1);

    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(stageFrameName)) {
        const QPixmap stagePixmap = cache->frame(stageFrameName);

        if (!stagePixmap.isNull()) {
            m_scene->setBackgroundBrush(QBrush(Qt::black));
            m_scene->setSceneRect(0, 0, kViewWidth, kViewHeight);

            m_mapSize = QSizeF(stagePixmap.width(), stagePixmap.height());
            m_mapOffset = QPointF(
                clampedCenteredOffset(kViewWidth, m_mapSize.width()),
                clampedCenteredOffset(kViewHeight, m_mapSize.height()));

            QGraphicsPixmapItem *background = m_scene->addPixmap(stagePixmap);
            background->setTransformationMode(Qt::FastTransformation);
            background->setCacheMode(QGraphicsItem::DeviceCoordinateCache);
            background->setPos(m_mapOffset);
            background->setZValue(-1000);

            m_usesRealBackground = true;
            return;
        }
    }


    m_scene->setBackgroundBrush(QBrush(QColor(164, 132, 86)));
    m_scene->setSceneRect(0, 0, kViewWidth, kViewHeight);

    QGraphicsSimpleTextItem *title =
        m_scene->addSimpleText("kingdon_rush - debug map fallback");
    title->setFont(QFont("Arial", 22, QFont::Bold));
    title->setBrush(QBrush(QColor(50, 35, 20)));
    title->setPos(24, 18);
    title->setZValue(100);
}

void BaseMap::resetMapTransform()
{
    m_mapOffset = QPointF(0, 0);
    m_mapSize = QSizeF(kViewWidth, kViewHeight);
}

QPointF BaseMap::mapToScene(const QPointF &mapPoint) const
{
    if (!m_usesRealBackground) {
        return mapPoint;
    }





    return QPointF(m_mapOffset.x() + mapPoint.x(),
                   m_mapOffset.y() + m_mapSize.height() - mapPoint.y());
}

QVector<QPointF> BaseMap::mapPathToScene(const QVector<QPointF> &mapPath) const
{
    QVector<QPointF> scenePath;
    scenePath.reserve(mapPath.size());

    for (const QPointF &point : mapPath) {
        scenePath.push_back(mapToScene(point));
    }

    return scenePath;
}

void BaseMap::drawRoadPath(const QVector<QPointF> &path)
{
    if (!m_scene || path.size() < 2) {
        return;
    }

    QPainterPath road;
    road.moveTo(path.first());
    for (int i = 1; i < path.size(); ++i) {
        road.lineTo(path[i]);
    }

    QGraphicsPathItem *roadShadow = m_scene->addPath(
        road,
        QPen(QColor(70, 50, 35, 120), 54, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    roadShadow->setZValue(-20);

    QGraphicsPathItem *roadBody = m_scene->addPath(
        road,
        QPen(QColor(204, 162, 96), 42, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    roadBody->setZValue(-19);
}

void BaseMap::setupHud()
{
    if (!m_scene) {
        return;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache && cache->contains(QStringLiteral("hud_background.png"))) {
        QPixmap hudPixmap = cache->frame(QStringLiteral("hud_background.png"));
        if (!hudPixmap.isNull()) {
            hudPixmap = hudPixmap.scaled(kHudRect.size().toSize(),
                                         Qt::KeepAspectRatio,
                                         Qt::SmoothTransformation);
            QGraphicsPixmapItem *hud = m_scene->addPixmap(hudPixmap);
            hud->setTransformationMode(Qt::FastTransformation);
            hud->setCacheMode(QGraphicsItem::DeviceCoordinateCache);
            hud->setPos(kHudRect.topLeft());
            hud->setZValue(190);
        }
    } else {
        m_scene->addRect(kHudRect,
                         QPen(QColor(142, 92, 42), 2),
                         QBrush(QColor(35, 23, 12, 200)))->setZValue(190);
    }



    const QFont hudFont(QStringLiteral("Arial"), 17, QFont::Bold);

    m_lifeText = m_scene->addSimpleText(QString(), hudFont);
    m_lifeText->setBrush(QBrush(Qt::white));
    m_lifeText->setZValue(202);

    m_goldText = m_scene->addSimpleText(QString(), hudFont);
    m_goldText->setBrush(QBrush(Qt::white));
    m_goldText->setZValue(202);

    m_waveText = m_scene->addSimpleText(QString(), hudFont);
    m_waveText->setBrush(QBrush(Qt::white));
    m_waveText->setZValue(202);



    m_messageText = nullptr;

    GameManager *manager = GameManager::instance();
    connect(manager, &GameManager::goldChanged, this, &BaseMap::updateGoldHud);
    connect(manager, &GameManager::lifeChanged, this, &BaseMap::updateLifeHud);
    connect(manager, &GameManager::waveChanged, this, &BaseMap::updateWaveHud);

    updateGoldHud(manager->gold());
    updateLifeHud(manager->life());
    updateWaveHud(manager->wave());
}

void BaseMap::setupSkillHud()
{
    if (!m_scene) {
        return;
    }

    const QRectF sceneRect = m_scene->sceneRect();
    const qreal top = sceneRect.bottom() - (kSkillPortraitSize - 20.0);




    m_fireballSkillRect = QRectF(sceneRect.left() + 10.0,
                                 top,
                                 kSkillPortraitSize,
                                 kSkillPortraitSize);
    m_reinforcementSkillRect = QRectF(sceneRect.left() + 120.0,
                                      top,
                                      kSkillPortraitSize,
                                      kSkillPortraitSize);

    m_fireballSkillItem = addPauseFrameItem(
        QStringLiteral("power_portrait_fireball_0001.png"),
        m_fireballSkillRect,
        780.0,
        kSkillFireballAction);
    m_reinforcementSkillItem = addPauseFrameItem(
        QStringLiteral("power_portrait_reinforcement_0001.png"),
        m_reinforcementSkillRect,
        780.0,
        kSkillReinforcementAction);

    m_fireballCooldownItem = new QGraphicsPixmapItem();
    m_fireballCooldownItem->setZValue(781.0);
    m_fireballCooldownItem->setAcceptedMouseButtons(Qt::NoButton);
    m_scene->addItem(m_fireballCooldownItem);

    m_reinforcementCooldownItem = new QGraphicsPixmapItem();
    m_reinforcementCooldownItem->setZValue(781.0);
    m_reinforcementCooldownItem->setAcceptedMouseButtons(Qt::NoButton);
    m_scene->addItem(m_reinforcementCooldownItem);


    m_fireballSkillHotArea = m_scene->addRect(
        m_fireballSkillRect,
        QPen(Qt::NoPen),
        QBrush(Qt::transparent));
    m_fireballSkillHotArea->setZValue(782.0);
    m_fireballSkillHotArea->setData(0, kSkillFireballAction);
    m_fireballSkillHotArea->setAcceptedMouseButtons(Qt::NoButton);

    m_reinforcementSkillHotArea = m_scene->addRect(
        m_reinforcementSkillRect,
        QPen(Qt::NoPen),
        QBrush(Qt::transparent));
    m_reinforcementSkillHotArea->setZValue(782.0);
    m_reinforcementSkillHotArea->setData(0, kSkillReinforcementAction);
    m_reinforcementSkillHotArea->setAcceptedMouseButtons(Qt::NoButton);

    m_activeSkill = ActiveSkill::None;
    m_fireballReady = false;
    m_reinforcementReady = false;
    m_fireballCooldownRemainingMs = kFireballCooldownMs;
    m_reinforcementCooldownRemainingMs = kReinforcementCooldownMs;
    resetSkillHud();
}

void BaseMap::resetSkillHud()
{
    m_activeSkill = ActiveSkill::None;
    updateSkillHud();
}

void BaseMap::updateSkillCooldown()
{
    if (m_runState != LevelRunState::Playing) {
        return;
    }

    if (!m_fireballReady) {
        m_fireballCooldownRemainingMs = qMax(
            0,
            m_fireballCooldownRemainingMs - kSkillCooldownTickMs);
        if (m_fireballCooldownRemainingMs == 0) {
            m_fireballReady = true;
        }
    }

    if (!m_reinforcementReady) {
        m_reinforcementCooldownRemainingMs = qMax(
            0,
            m_reinforcementCooldownRemainingMs - kSkillCooldownTickMs);
        if (m_reinforcementCooldownRemainingMs == 0) {
            m_reinforcementReady = true;
        }
    }

    if (m_fireballReady && m_reinforcementReady) {
        m_skillCooldownTimer.stop();
    }

    updateSkillHud();
}

void BaseMap::updateSkillHud()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache) {
        return;
    }

    const QString fireballFrame =
        (m_activeSkill == ActiveSkill::Fireball && m_fireballReady)
            ? QStringLiteral("power_portrait_fireball_0002.png")
            : QStringLiteral("power_portrait_fireball_0001.png");
    applySkillFrame(m_fireballSkillItem,
                    fireballFrame,
                    m_fireballSkillRect);

    const QString reinforcementFrame =
        (m_activeSkill == ActiveSkill::Reinforcement && m_reinforcementReady)
            ? QStringLiteral("power_portrait_reinforcement_0002.png")
            : QStringLiteral("power_portrait_reinforcement_0001.png");
    applySkillFrame(m_reinforcementSkillItem,
                    reinforcementFrame,
                    m_reinforcementSkillRect);

    if (!cache->contains(QStringLiteral("power_loading.png"))) {
        return;
    }

    const QPixmap loadingPixmap = cache->frame(QStringLiteral("power_loading.png"));
    const QSize targetSize(qRound(kSkillPortraitSize),
                           qRound(kSkillPortraitSize));

    if (m_fireballCooldownItem) {
        if (m_fireballReady) {
            m_fireballCooldownItem->setVisible(false);
        } else {
            const qreal ratio = qBound<qreal>(
                0.0,
                static_cast<qreal>(m_fireballCooldownRemainingMs)
                    / kFireballCooldownMs,
                1.0);
            const QPixmap cooldownOverlay = createRadialCooldownPixmap(
                loadingPixmap,
                targetSize,
                ratio);
            m_fireballCooldownItem->setPixmap(cooldownOverlay);
            m_fireballCooldownItem->setPos(m_fireballSkillRect.topLeft());
            m_fireballCooldownItem->setVisible(!cooldownOverlay.isNull());
        }
    }

    if (m_reinforcementCooldownItem) {
        if (m_reinforcementReady) {
            m_reinforcementCooldownItem->setVisible(false);
        } else {
            const qreal ratio = qBound<qreal>(
                0.0,
                static_cast<qreal>(m_reinforcementCooldownRemainingMs)
                    / kReinforcementCooldownMs,
                1.0);
            const QPixmap cooldownOverlay = createRadialCooldownPixmap(
                loadingPixmap,
                targetSize,
                ratio);
            m_reinforcementCooldownItem->setPixmap(cooldownOverlay);
            m_reinforcementCooldownItem->setPos(
                m_reinforcementSkillRect.topLeft());
            m_reinforcementCooldownItem->setVisible(
                !cooldownOverlay.isNull());
        }
    }
}

void BaseMap::setActiveSkill(ActiveSkill skill)
{
    if (skill == ActiveSkill::Fireball && !m_fireballReady) {
        skill = ActiveSkill::None;
    } else if (skill == ActiveSkill::Reinforcement &&
               !m_reinforcementReady) {
        skill = ActiveSkill::None;
    }

    m_activeSkill = skill;
    updateSkillHud();
}

bool BaseMap::handleSkillButtonClick(int actionType)
{
    ActiveSkill requestedSkill = ActiveSkill::None;
    bool ready = false;

    if (actionType == kSkillFireballAction) {
        requestedSkill = ActiveSkill::Fireball;
        ready = m_fireballReady;
    } else if (actionType == kSkillReinforcementAction) {
        requestedSkill = ActiveSkill::Reinforcement;
        ready = m_reinforcementReady;
    } else {
        return false;
    }

    if (m_runState != LevelRunState::Playing || isPaused() || isGameOver()) {
        return true;
    }

    if (!ready) {
        return true;
    }

    SoundManager::playClickEffect();
    closeTowerPanleLayer();
    closeUpdatePanleLayer();
    cancelRallyPointPlacement();

    setActiveSkill(m_activeSkill == requestedSkill
                       ? ActiveSkill::None
                       : requestedSkill);
    return true;
}

bool BaseMap::handleSkillPlacement(const QPointF &scenePoint)
{
    if (m_activeSkill == ActiveSkill::None) {
        return false;
    }

    const bool skillReady =
        (m_activeSkill == ActiveSkill::Fireball && m_fireballReady) ||
        (m_activeSkill == ActiveSkill::Reinforcement && m_reinforcementReady);

    if (!m_scene || !skillReady || m_runState != LevelRunState::Playing) {
        setActiveSkill(ActiveSkill::None);
        return true;
    }

    const QRectF sceneRect = m_scene->sceneRect();
    const QRectF pauseRect(sceneRect.right() - 76.0,
                           sceneRect.top(),
                           76.0,
                           82.0);



    if (!sceneRect.contains(scenePoint) ||
        kHudRect.contains(scenePoint) ||
        pauseRect.contains(scenePoint) ||
        skillUiContains(scenePoint)) {
        return true;
    }

    if (m_activeSkill == ActiveSkill::Fireball) {
        SoundManager::playFireballUnleash();
        spawnFireballRain(scenePoint);
        startFireballCooldown();
        return true;
    }

    spawnReinforcements(scenePoint);
    showSkillPlacementFeedback(scenePoint);
    SoundManager::playReinforcement();
    startReinforcementCooldown();
    return true;
}

bool BaseMap::skillUiContains(const QPointF &scenePoint) const
{
    return m_fireballSkillRect.contains(scenePoint) ||
           m_reinforcementSkillRect.contains(scenePoint);
}

void BaseMap::startFireballCooldown()
{
    setActiveSkill(ActiveSkill::None);
    m_fireballReady = false;
    m_fireballCooldownRemainingMs = kFireballCooldownMs;
    updateSkillHud();

    if (m_runState == LevelRunState::Playing && !isPaused() &&
        !m_skillCooldownTimer.isActive()) {
        m_skillCooldownTimer.start(kSkillCooldownTickMs);
    }
}

void BaseMap::startReinforcementCooldown()
{
    setActiveSkill(ActiveSkill::None);
    m_reinforcementReady = false;
    m_reinforcementCooldownRemainingMs = kReinforcementCooldownMs;
    updateSkillHud();

    if (m_runState == LevelRunState::Playing && !isPaused() &&
        !m_skillCooldownTimer.isActive()) {
        m_skillCooldownTimer.start(kSkillCooldownTickMs);
    }
}

void BaseMap::reduceSkillCooldowns(int milliseconds)
{
    if (milliseconds <= 0) {
        return;
    }

    if (!m_fireballReady) {
        m_fireballCooldownRemainingMs = qMax(
            0,
            m_fireballCooldownRemainingMs - milliseconds);
        m_fireballReady = m_fireballCooldownRemainingMs == 0;
    }

    if (!m_reinforcementReady) {
        m_reinforcementCooldownRemainingMs = qMax(
            0,
            m_reinforcementCooldownRemainingMs - milliseconds);
        m_reinforcementReady = m_reinforcementCooldownRemainingMs == 0;
    }

    if (m_fireballReady && m_reinforcementReady) {
        m_skillCooldownTimer.stop();
    } else if (m_runState == LevelRunState::Playing && !isPaused() &&
               !m_skillCooldownTimer.isActive()) {
        m_skillCooldownTimer.start(kSkillCooldownTickMs);
    }

    updateSkillHud();
}

void BaseMap::spawnFireballRain(const QPointF &scenePoint)
{
    if (!m_scene) {
        return;
    }



    const QVector<QPair<QPointF, QPointF>> trajectories = {
        {QPointF(-30.0, -300.0), QPointF(-30.0, 20.0)},
        {QPointF(0.0, -350.0), QPointF(0.0, -30.0)},
        {QPointF(30.0, -280.0), QPointF(30.0, 40.0)}
    };

    const QRectF safeRect = m_scene->sceneRect().adjusted(8.0, 8.0, -8.0, -8.0);

    for (const auto &trajectory : trajectories) {
        QPointF impactPoint = scenePoint + trajectory.second;
        impactPoint.setX(qBound(safeRect.left(), impactPoint.x(), safeRect.right()));
        impactPoint.setY(qBound(safeRect.top(), impactPoint.y(), safeRect.bottom()));


        const QPointF startPoint = scenePoint + trajectory.first;

        FireBall *fireball = new FireBall();
        m_scene->addItem(fireball);
        fireball->shoot(startPoint, impactPoint);
    }
}

void BaseMap::spawnReinforcements(const QPointF &scenePoint)
{
    if (!m_scene) {
        return;
    }

    const QVector<QPair<ReinforceSoldier::Variant, QPointF>> soldiers = {
        {ReinforceSoldier::Variant::Spearman, QPointF(15.0, -20.0)},
        {ReinforceSoldier::Variant::Swordsman, QPointF(-15.0, -20.0)}
    };

    for (const auto &entry : soldiers) {
        const QPointF spawnPoint = scenePoint + entry.second;
        ReinforceSoldier *soldier = new ReinforceSoldier(entry.first);
        soldier->setPos(spawnPoint);
        soldier->setZValue(spawnPoint.y() / 10.0 + 5.0);
        m_scene->addItem(soldier);



        soldier->runToLocation(spawnPoint);
        soldier->startLifetime();
    }
}

void BaseMap::showSkillPlacementFeedback(const QPointF &scenePoint)
{
    if (!m_scene) {
        return;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache || !cache->contains(
                      QStringLiteral("confirm_feedback_layer2_0001.png"))) {
        return;
    }

    const QPixmap pixmap = cache->frame(
        QStringLiteral("confirm_feedback_layer2_0001.png"));
    if (pixmap.isNull()) {
        return;
    }

    PlacementFeedbackItem *feedback = new PlacementFeedbackItem(pixmap);
    feedback->setPos(scenePoint);
    m_scene->addItem(feedback);
    feedback->start();
}

void BaseMap::applySkillFrame(QGraphicsPixmapItem *item,
                              const QString &frameName,
                              const QRectF &targetRect)
{
    if (!item || targetRect.isEmpty()) {
        return;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache || !cache->contains(frameName)) {
        return;
    }

    const QPixmap source = cache->frame(frameName);
    if (source.isNull()) {
        return;
    }

    const QPixmap scaled = source.scaled(targetRect.size().toSize(),
                                         Qt::KeepAspectRatio,
                                         Qt::SmoothTransformation);
    item->setPixmap(scaled);
    item->setPos(targetRect.x() + (targetRect.width() - scaled.width()) / 2.0,
                 targetRect.y() + (targetRect.height() - scaled.height()) / 2.0);
    item->setTransformationMode(Qt::FastTransformation);
}

void BaseMap::setupPauseButton()
{
    if (!m_scene) {
        return;
    }

    const QRectF rect(1124.0, 18.0, 58.0, 58.0);
    addPauseFrameItem(QStringLiteral("hud_buttons_0001.png"), rect, 781, 100);


    m_pauseButton = m_scene->addRect(rect.adjusted(-4.0, -4.0, 4.0, 4.0),
                                     QPen(Qt::NoPen),
                                     QBrush(Qt::transparent));
    m_pauseButton->setZValue(782);
    m_pauseButton->setData(0, 100);
    m_pauseButton->setAcceptedMouseButtons(Qt::NoButton);
}

QGraphicsPixmapItem *BaseMap::addPauseFrameItem(const QString &frameName,
                                                const QRectF &targetRect,
                                                qreal zValue,
                                                int actionType,
                                                bool keepAspect)
{
    if (!m_scene) {
        return nullptr;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (!cache || !cache->contains(frameName)) {
        qWarning() << "BaseMap: missing pause frame" << frameName;
        return nullptr;
    }

    const QPixmap pixmap = cache->frame(frameName);
    if (pixmap.isNull()) {
        return nullptr;
    }

    const QPixmap scaled = pixmap.scaled(targetRect.size().toSize(),
                                         keepAspect ? Qt::KeepAspectRatio : Qt::IgnoreAspectRatio,
                                         Qt::SmoothTransformation);
    QGraphicsPixmapItem *item = m_scene->addPixmap(scaled);
    item->setTransformationMode(Qt::SmoothTransformation);
    item->setCacheMode(QGraphicsItem::DeviceCoordinateCache);
    item->setZValue(zValue);
    item->setPos(targetRect.x() + (targetRect.width() - scaled.width()) / 2.0,
                 targetRect.y() + (targetRect.height() - scaled.height()) / 2.0);

    if (actionType != 0) {
        item->setData(0, actionType);
    }

    item->setAcceptedMouseButtons(Qt::NoButton);
    return item;
}

void BaseMap::drawPauseOptionPanel(const QPointF &center)
{

    QGraphicsPixmapItem *item = nullptr;

    item = addPauseFrameItem(QStringLiteral("options_chain.png"),
                             QRectF(center.x() - 235.0, center.y() - 360.0, 64.0, 190.0),
                             1001);
    if (item) { m_pauseMenuItems.push_back(item); }

    item = addPauseFrameItem(QStringLiteral("options_chain.png"),
                             QRectF(center.x() + 171.0, center.y() - 360.0, 64.0, 190.0),
                             1001);
    if (item) { m_pauseMenuItems.push_back(item); }

    for (int j = -11; j <= 11; ++j) {
        item = addPauseFrameItem(QStringLiteral("options_tileTop_center.png"),
                                 QRectF(center.x() + 32.0 * j - 17.0, center.y() - 176.0 - 18.0, 34.0, 36.0),
                                 1002);
        if (item) { m_pauseMenuItems.push_back(item); }

        item = addPauseFrameItem(QStringLiteral("options_tileTop_center.png"),
                                 QRectF(center.x() + 32.0 * j - 17.0, center.y() + 176.0 - 18.0, 34.0, 36.0),
                                 1002);
        if (item) {
            item->setTransformOriginPoint(item->boundingRect().center());
            item->setTransform(QTransform::fromScale(1.0, -1.0), true);
            m_pauseMenuItems.push_back(item);
        }
    }

    for (int j = -42; j <= 42; ++j) {
        item = addPauseFrameItem(QStringLiteral("options_tileMid_center.png"),
                                 QRectF(center.x() + 8.5 * j - 6.0, center.y() - 58.0 - 59.0, 12.0, 118.0),
                                 1001, 0, false);
        if (item) { m_pauseMenuItems.push_back(item); }

        item = addPauseFrameItem(QStringLiteral("options_tileMid_center.png"),
                                 QRectF(center.x() + 8.5 * j - 6.0, center.y() + 58.0 - 59.0, 12.0, 118.0),
                                 1001, 0, false);
        if (item) { m_pauseMenuItems.push_back(item); }
    }

    const struct PanelPiece { const char *name; qreal w; qreal h; qreal x; qreal y; } pieces[] = {
        {"options_tileMid_left.png", 42.0, 128.0, -372.0, -58.0},
        {"options_tileMid_left.png", 42.0, 128.0, -372.0,  58.0},
        {"options_tileMid_right.png", 42.0, 128.0, 372.0, -58.0},
        {"options_tileMid_right.png", 42.0, 128.0, 372.0,  58.0},
        {"options_tileTop_left.png", 100.0, 112.0, -347.0, -176.0},
        {"options_tileTop_left.png", 100.0, 112.0,  347.0, -176.0},
        {"options_tileTop_cut.png", 64.0, 112.0, -266.0, -176.0},
        {"options_tileTop_cut.png", 64.0, 112.0,  266.0, -176.0},
        {"options_tileTop_deco.png", 48.0, 112.0, -220.0, -176.0},
        {"options_tileTop_deco.png", 48.0, 112.0,  220.0, -176.0}
    };

    for (const PanelPiece &piece : pieces) {
        item = addPauseFrameItem(QString::fromLatin1(piece.name),
                                 QRectF(center.x() + piece.x - piece.w / 2.0,
                                        center.y() + piece.y - piece.h / 2.0,
                                        piece.w,
                                        piece.h),
                                 1002);
        if (item) { m_pauseMenuItems.push_back(item); }
    }
}

QGraphicsPixmapItem *BaseMap::createPauseMenuButton(const QString &frameName,
                                                    const QRectF &rect,
                                                    int actionType)
{
    if (!m_scene) {
        return nullptr;
    }

    QGraphicsPixmapItem *button = addPauseFrameItem(frameName, rect, 1004, actionType);
    if (button) {
        m_pauseMenuItems.push_back(button);
    }


    QGraphicsRectItem *hotArea = m_scene->addRect(rect.adjusted(-8.0, -8.0, 8.0, 8.0),
                                                  QPen(Qt::NoPen),
                                                  QBrush(Qt::transparent));
    hotArea->setZValue(1005);
    hotArea->setData(0, actionType);
    hotArea->setAcceptedMouseButtons(Qt::NoButton);
    m_pauseMenuItems.push_back(hotArea);

    return button;
}

void BaseMap::openPauseMenu()
{
    if (isGameOver() || isPaused() || m_runState != LevelRunState::Playing || !m_scene) {
        return;
    }

    closeTowerPanleLayer();
    closeUpdatePanleLayer();
    cancelRallyPointPlacement();
    setPaused(true);

    QGraphicsRectItem *shade = m_scene->addRect(m_scene->sceneRect(),
                                                QPen(Qt::NoPen),
                                                QBrush(QColor(0, 0, 0, 95)));
    shade->setZValue(999);
    shade->setData(0, 0);
    shade->setAcceptedMouseButtons(Qt::NoButton);
    m_pauseMenuItems.push_back(shade);

    const QPointF center(kViewWidth / 2.0, kViewHeight / 2.0 - 20.0);
    drawPauseOptionPanel(center);

    createPauseMenuButton(QStringLiteral("options_close_0001.png"),
                          QRectF(center.x() + 300.0, center.y() - 220.0, 74.0, 74.0),
                          101);
    createPauseMenuButton(QStringLiteral("options_buttons_0003.png"),
                          QRectF(center.x() - 305.0, center.y() + 80.0, 296.0, 112.0),
                          102);
    createPauseMenuButton(QStringLiteral("options_buttons_0001.png"),
                          QRectF(center.x() + 5.0, center.y() + 80.0, 296.0, 112.0),
                          103);
}

void BaseMap::closePauseMenu()
{
    for (QGraphicsItem *item : m_pauseMenuItems) {
        if (!item) {
            continue;
        }

        if (m_scene && item->scene() == m_scene) {
            m_scene->removeItem(item);
        }

        delete item;
    }

    m_pauseMenuItems.clear();
}

void BaseMap::setPaused(bool paused)
{
    if (!m_scene || isGameOver()) {
        return;
    }

    if (paused) {
        if (m_runState != LevelRunState::Playing) {
            return;
        }

        m_runState = LevelRunState::Paused;
        m_spawnTimerWasActiveBeforePause = m_spawnTimer.isActive();
        m_waveCheckTimerWasActiveBeforePause = m_waveCheckTimer.isActive();
        m_nextWaveFlagTimerWasActiveBeforePause = m_nextWaveFlagTimer.isActive();
        m_skillCooldownTimerWasActiveBeforePause = m_skillCooldownTimer.isActive();

        m_spawnTimer.stop();
        m_waveCheckTimer.stop();
        m_nextWaveFlagTimer.stop();
        m_skillCooldownTimer.stop();
        SoundManager::stopSoldiersFighting();
    } else {
        if (m_runState != LevelRunState::Paused) {
            return;
        }

        m_runState = LevelRunState::Playing;
    }

    for (WaveFlag *waveFlag : m_waveFlags) {
        if (waveFlag) {
            waveFlag->setPaused(paused);
        }
    }

    const QList<QGraphicsItem *> items = m_scene->items();
    for (QGraphicsItem *item : items) {
        if (BaseTower *tower = dynamic_cast<BaseTower *>(item)) {
            tower->setPaused(paused);
        } else if (BaseSoldier *soldier = dynamic_cast<BaseSoldier *>(item)) {
            soldier->setPaused(paused);
        } else if (BaseMonster *monster = dynamic_cast<BaseMonster *>(item)) {
            monster->setPaused(paused);
        } else if (Bullet *bullet = dynamic_cast<Bullet *>(item)) {
            bullet->setPaused(paused);
        } else if (EffectAnimationItem *effect = dynamic_cast<EffectAnimationItem *>(item)) {
            effect->setPaused(paused);
        }
    }

    if (!paused) {
        if (m_spawnTimerWasActiveBeforePause) {
            m_spawnTimer.start(1000);
        }
        if (m_waveCheckTimerWasActiveBeforePause) {
            m_waveCheckTimer.start(500);
        }
        if (m_nextWaveFlagTimerWasActiveBeforePause) {
            m_nextWaveFlagTimer.start(15000);
        }
        if (m_skillCooldownTimerWasActiveBeforePause &&
            ((!m_fireballReady && m_fireballCooldownRemainingMs > 0) ||
             (!m_reinforcementReady &&
              m_reinforcementCooldownRemainingMs > 0))) {
            m_skillCooldownTimer.start(kSkillCooldownTickMs);
        }
    }
}

bool BaseMap::isPaused() const
{
    return m_runState == LevelRunState::Paused;
}

bool BaseMap::pauseMenuContains(QGraphicsItem *item) const
{
    return item && m_pauseMenuItems.contains(item);
}

void BaseMap::onWaveStarted(int waveIndex)
{
    Q_UNUSED(waveIndex);
}

int BaseMap::initialSpawnDelayForWave(int waveIndex) const
{
    Q_UNUSED(waveIndex);
    return 1000;
}

bool BaseMap::spawnMonsterByTypeOnPath(int type, int road, int path, bool playIntroAnimation)
{
    MonsterSpawnRequest request;
    request.type = type;
    request.road = road;
    request.path = path;

    const QVector<QPointF> monsterPath = pathForSpawnRequest(request);
    if (monsterPath.size() < 2) {
        return false;
    }

    onMonsterSpawnRequested(type, monsterPath, playIntroAnimation);
    return true;
}

void BaseMap::addOrnaments()
{

}

void BaseMap::addTerrain(const QPointF &pos, int tag)
{
    if (!m_scene) {
        return;
    }

    const QPointF scenePos = mapToScene(pos);

    Terrain *terrain = new Terrain(tag);
    terrain->setPos(scenePos);
    terrain->setZValue(scenePos.y() / 10.0);
    connect(terrain, &Terrain::clicked, this, &BaseMap::onTerrainClicked);

    m_scene->addItem(terrain);
    m_terrains.push_back(terrain);
}

void BaseMap::spawnNextMonster()
{
    if (isGameOver() || m_runState != LevelRunState::Playing) {
        m_spawnTimer.stop();
        return;
    }

    if (m_waveVector.isEmpty()) {
        spawnPrototypeMonster();
        return;
    }

    spawnWaveBatch();
}

void BaseMap::spawnPrototypeMonster()
{
    if (!m_scene || m_mainPath.size() < 2) {
        return;
    }

    if (m_spawnedCount >= m_spawnTargetCount) {
        m_spawnTimer.stop();
        m_allWavesSpawned = true;
        showMessage("This prototype wave has finished spawning.");
        checkLevelEnd();
        return;
    }

    BaseMonster *monster = createMonsterByType(0, m_mainPath);

    if (!monster) {
        return;
    }

    connect(monster, &BaseMonster::reachedGoal,
            this, &BaseMap::onMonsterReachedGoal);
    connect(monster, &BaseMonster::killed,
            this, &BaseMap::onMonsterKilled);
    connect(monster, &BaseMonster::spawnRequested,
            this, &BaseMap::onMonsterSpawnRequested);

    m_scene->addItem(monster);
    monster->startWalking();

    GameManager::instance()->registerMonster(monster);

    ++m_spawnedCount;
}

void BaseMap::spawnWaveBatch()
{
    if (!m_scene || m_waveVector.isEmpty()) {
        return;
    }

    const int waveCount = configuredWaveCount();

    if (m_currentWave < 0 || m_currentWave >= waveCount) {
        m_spawnTimer.stop();
        return;
    }

    const MonsterWave &wave = m_waveVector.at(m_currentWave);

    if (m_currentBatch >= wave.size()) {
        m_spawnTimer.stop();
        m_currentBatch = 0;

        if (m_currentWave != waveCount - 1) {
            showMessage("Next wave flag will appear in 15 seconds.");
            SoundManager::playNextWaveReady();
            m_nextWaveFlagTimer.start(15000);
        } else {
            m_allWavesSpawned = true;
            showMessage("All configured waves have spawned.");
            checkLevelEnd();
        }

        return;
    }

    const MonsterSpawnBatch &batch = wave.at(m_currentBatch);

    for (const MonsterSpawnRequest &request : batch) {
        if (request.type < 0) {
            continue;
        }

        const QVector<QPointF> path = pathForSpawnRequest(request);
        BaseMonster *monster = createMonsterByType(request.type, path);

        if (!monster) {
            qWarning() << "BaseMap: monster type is not implemented yet" << request.type;
            continue;
        }

        connect(monster, &BaseMonster::reachedGoal,
                this, &BaseMap::onMonsterReachedGoal);
        connect(monster, &BaseMonster::killed,
                this, &BaseMap::onMonsterKilled);
        connect(monster, &BaseMonster::spawnRequested,
                this, &BaseMap::onMonsterSpawnRequested);

        m_scene->addItem(monster);
        monster->startWalking();

        GameManager::instance()->registerMonster(monster);
        ++m_spawnedCount;
    }

    ++m_currentBatch;
}

BaseMonster *BaseMap::createMonsterByType(int type, const QVector<QPointF> &path) const
{
    if (path.size() < 2) {
        return nullptr;
    }

    switch (type) {
    case static_cast<int>(MonsterType::Thug):
        return new Thug(path);
    case static_cast<int>(MonsterType::Raider):
        return new Raider(path);
    case static_cast<int>(MonsterType::Wolf):
        return new Wolf(path);
    case static_cast<int>(MonsterType::Immortal):
        return new Immortal(path);
    case static_cast<int>(MonsterType::Fallen):
        return new Fallen(path);
    case static_cast<int>(MonsterType::WaspHornet):
        return new WaspHornet(path);
    case static_cast<int>(MonsterType::WaspQueen):
        return new WaspQueen(path);
    case static_cast<int>(MonsterType::Scorpion):
        return new Scorpion(path);
    case static_cast<int>(MonsterType::Tremor):
        return new Tremor(path);
    case static_cast<int>(MonsterType::Munra):
        return new Munra(path);
    case static_cast<int>(MonsterType::Executioner):
        return new Executioner(path);
    case static_cast<int>(MonsterType::BossEfreeti):
        return new BossEfreeti(path, m_paths);
    case static_cast<int>(MonsterType::Efreeti):
        if (levelId() == 10) {
            return new BossCanibal(path, m_paths);
        }
        return new Efreeti(path);
    case static_cast<int>(MonsterType::Canibal):
        return new Canibal(path);
    case static_cast<int>(MonsterType::Gorilla):
        return new Gorilla(path);
    case static_cast<int>(MonsterType::Hunter):
        return new Hunter(path);
    case static_cast<int>(MonsterType::Priest):
        return new Priest(path);
    case static_cast<int>(MonsterType::Shaman):
        return new Shaman(path);
    case static_cast<int>(MonsterType::Shield):
        return new Shield(path);
    case static_cast<int>(MonsterType::WingRider):
        return new WingRider(path);
    case static_cast<int>(MonsterType::Blazefang):
        return new Blazefang(path);
    case static_cast<int>(MonsterType::Broodguard):
        return new Broodguard(path);
    case static_cast<int>(MonsterType::Elite):
        return new Elite(path);
    case static_cast<int>(MonsterType::Myrmidon):
        return new Myrmidon(path);
    case static_cast<int>(MonsterType::Nightscale):
        return new Nightscale(path);
    case static_cast<int>(MonsterType::Quetzal):
        return new Quetzal(path);
    case static_cast<int>(MonsterType::BossCanibal):
        return new BossCanibal(path, m_paths);
    case static_cast<int>(MonsterType::CanibalOffspring):
        return new CanibalOffspring(path);
    default:
        return nullptr;
    }
}

QVector<QPointF> BaseMap::pathForSpawnRequest(const MonsterSpawnRequest &request) const
{
    if (request.road >= 0 && request.road < m_paths.size()) {
        const QVector<QVector<QPointF>> &roadPaths = m_paths.at(request.road);

        if (request.path >= 0 && request.path < roadPaths.size()) {
            return roadPaths.at(request.path);
        }
    }

    return m_mainPath;
}

void BaseMap::checkPrototypeVictory()
{
    checkLevelEnd();
}

void BaseMap::checkLevelEnd()
{
    if (isGameOver() || m_runState != LevelRunState::Playing) {
        return;
    }

    if (GameManager::instance()->life() <= 0) {
        enterFailure();
        return;
    }





    if (m_allWavesSpawned && activeMonsterCount() == 0) {
        enterVictory();
    }
}

void BaseMap::enterVictory()
{
    if (isGameOver() || isPaused()) {
        return;
    }

    m_runState = LevelRunState::Victory;
    stopLevelForResult();

    const int life = GameManager::instance()->life();
    int stars = 1;
    if (life >= 18) {
        stars = 3;
    } else if (life > 10) {
        stars = 2;
    }

    emit levelFinished(true, stars);
}

void BaseMap::enterFailure()
{
    if (isGameOver() || isPaused()) {
        return;
    }

    m_runState = LevelRunState::Failure;
    stopLevelForResult();
    stopActiveMonsters();

    emit levelFinished(false, 0);
}

void BaseMap::stopLevelForResult()
{


    SoundManager::stopMusic();
    SoundManager::stopBattleEffects();

    m_spawnTimer.stop();
    m_waveCheckTimer.stop();
    m_nextWaveFlagTimer.stop();
    m_skillCooldownTimer.stop();
    setActiveSkill(ActiveSkill::None);

    for (WaveFlag *waveFlag : m_waveFlags) {
        if (waveFlag) {
            waveFlag->resetAfterWaveStarted();
        }
    }

    closeTowerPanleLayer();
    closeUpdatePanleLayer();
    closePauseMenu();
}

void BaseMap::stopActiveMonsters()
{
    const QVector<QPointer<BaseMonster>> monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monster : monsters) {
        if (monster) {
            monster->stopWalking();
        }
    }
}

int BaseMap::activeMonsterCount() const
{
    int count = 0;
    const QVector<QPointer<BaseMonster>> monsters = GameManager::instance()->monsters();

    for (const QPointer<BaseMonster> &monster : monsters) {
        if (monster && !monster->isDead()) {
            ++count;
        }
    }

    return count;
}

bool BaseMap::isGameOver() const
{
    return m_runState == LevelRunState::Victory ||
           m_runState == LevelRunState::Failure;
}

void BaseMap::onMonsterSpawnRequested(int type,
                                      const QVector<QPointF> &path,
                                      bool playIntroAnimation)
{
    if (!m_scene || isGameOver() || path.size() < 2) {
        return;
    }

    BaseMonster *monster = createMonsterByType(type, path);
    if (!monster) {
        return;
    }

    connect(monster, &BaseMonster::reachedGoal,
            this, &BaseMap::onMonsterReachedGoal);
    connect(monster, &BaseMonster::killed,
            this, &BaseMap::onMonsterKilled);
    connect(monster, &BaseMonster::spawnRequested,
            this, &BaseMap::onMonsterSpawnRequested);

    m_scene->addItem(monster);
    GameManager::instance()->registerMonster(monster);

    if (playIntroAnimation && type == static_cast<int>(MonsterType::Fallen)) {
        monster->startWalkingWithIntro(QStringLiteral("Fallen_birth"));
    } else {
        monster->startWalking();
    }
}

void BaseMap::onMonsterReachedGoal(BaseMonster *monster)
{
    GameManager::instance()->unregisterMonster(monster);

    if (!isGameOver()) {
        GameManager::instance()->loseLife(1);
        SoundManager::playLoseLife();
        showMessage("A monster reached the goal. Life -1.");

        if (GameManager::instance()->life() <= 0) {
            enterFailure();
            return;
        }

        checkLevelEnd();
    }
}

void BaseMap::onMonsterKilled(BaseMonster *monster)
{
    if (!monster) {
        return;
    }

    GameManager::instance()->unregisterMonster(monster);

    if (!isGameOver()) {
        GameManager::instance()->addGold(monster->rewardGold());
        showMessage(QString("Monster killed. Gold +%1.").arg(monster->rewardGold()));
        checkLevelEnd();
    }
}

void BaseMap::updateGoldHud(int gold)
{
    if (m_goldText) {
        m_goldText->setText(QString::number(gold));
        centerTextAt(m_goldText, kHudGoldCenter);
    }
}

void BaseMap::updateLifeHud(int life)
{
    if (m_lifeText) {
        m_lifeText->setText(QString::number(life));
        centerTextAt(m_lifeText, kHudLifeCenter);
    }
}

void BaseMap::updateWaveHud(int wave)
{
    if (!m_waveText) {
        return;
    }

    if (m_maxWave > 0) {
        m_waveText->setText(QStringLiteral("%1/%2").arg(wave).arg(m_maxWave));
    } else {
        m_waveText->setText(QString::number(wave));
    }

    centerTextAt(m_waveText, kHudWaveCenter);
}

void BaseMap::showMessage(const QString &message)
{
    if (m_messageText) {
        m_messageText->setText(message);
    }
}

void BaseMap::onTerrainClicked(Terrain *terrain)
{
    cancelRallyPointPlacement();

    if (isGameOver() || isPaused()) {
        return;
    }

    if (!terrain || !m_scene) {
        return;
    }

    closeUpdatePanleLayer();


    if (terrain->hasTower()) {
        showMessage(QString("Terrain #%1 already has a tower.").arg(terrain->tag()));
        return;
    }

    if (m_towerPanleLayer && m_towerPanleLayer->terrain() == terrain) {
        closeTowerPanleLayer();
        return;
    }

    closeTowerPanleLayer();

    m_towerPanleLayer = new TowerPanleLayer(terrain);
    m_towerPanleLayer->setPos(terrain->pos());
    m_towerPanleLayer->setZValue(600);

    m_scene->addItem(m_towerPanleLayer);

    connect(m_towerPanleLayer, &TowerPanleLayer::buildRequested,
            this, &BaseMap::onBuildRequested);

    connect(m_towerPanleLayer, &TowerPanleLayer::previewRequested,
            this, &BaseMap::onPreviewRequested);

    showMessage(QString("Choose a tower for terrain #%1.").arg(terrain->tag()));
}

void BaseMap::onBuildRequested(Terrain *terrain, int type, int money)
{
    cancelRallyPointPlacement();

    Q_UNUSED(money);

    if (isGameOver() || isPaused()) {
        return;
    }

    if (!terrain || !m_scene) {
        return;
    }

    if (terrain->hasTower()) {
        showMessage(QString("Terrain #%1 already has a tower.").arg(terrain->tag()));
        closeTowerPanleLayer();
        return;
    }

    BaseTower *tower = nullptr;

    switch (type) {
    case BaseBuildIcon::Archer:
        tower = new ArcherTowerLv1();
        break;
    case BaseBuildIcon::Mage:
        tower = new MageTowerLv1();
        break;
    case BaseBuildIcon::Artillery:
        tower = new ArtilleryTowerLv1();
        break;
    case BaseBuildIcon::Barracks:
        tower = new BarracksTowerLv1();
        break;
    default:
        showMessage(QString("%1 tower is not implemented yet.")
                        .arg(towerNameForType(type)));
        return;
    }

    const int cost = tower->buildMoney();

    if (!GameManager::instance()->spendGold(cost)) {
        delete tower;
        showMessage(QString("Not enough gold to build %1 Tower Lv1. Need %2.")
                        .arg(towerNameForType(type))
                        .arg(cost));
        return;
    }

    tower->setTerrain(terrain);
    tower->setPos(terrain->pos() + QPointF(0, -20));
    tower->setZValue(terrain->zValue() + 20);

    m_scene->addItem(tower);

    terrain->setHasTower(true);
    terrain->hide();

    connectTowerSignals(tower);
    tower->buildTower();

    closeTowerPanleLayer();

    showMessage(QString("Constructing %1 Tower Lv1 on terrain #%2...")
                    .arg(towerNameForType(type))
                    .arg(terrain->tag()));

}

void BaseMap::onPreviewRequested(Terrain *terrain, int type)
{
    if (isPaused() || !terrain) {
        return;
    }

    showMessage(QString("Preview %1 tower on terrain #%2.")
                    .arg(towerNameForType(type))
                    .arg(terrain->tag()));
}

void BaseMap::closeTowerPanleLayer()
{
    if (!m_towerPanleLayer) {
        return;
    }

    TowerPanleLayer *layer = m_towerPanleLayer;
    m_towerPanleLayer = nullptr;

    if (m_scene && layer->scene() == m_scene) {
        m_scene->removeItem(layer);
    }

    layer->deleteLater();
}


QString BaseMap::towerNameForType(int type) const
{
    switch (type) {
    case BaseBuildIcon::Archer:
        return "Archer";
    case BaseBuildIcon::Barracks:
        return "Barracks";
    case BaseBuildIcon::Mage:
        return "Mage";
    case BaseBuildIcon::Artillery:
        return "Artillery";
    default:
        return "Unknown";
    }
}

void BaseMap::onTowerClicked(BaseTower *tower)
{
    cancelRallyPointPlacement();

    if (isGameOver() || isPaused()) {
        return;
    }

    if (!tower || !m_scene) {
        return;
    }

    closeTowerPanleLayer();

    if (m_updatePanleLayer && m_updatePanleLayer->tower() == tower) {
        closeUpdatePanleLayer();
        return;
    }

    closeUpdatePanleLayer();

    m_updatePanleLayer = new UpdatePanleLayer(tower,
                                              canUpgradeTower(tower),
                                              advancedIconForTower(tower, 1),
                                              advancedIconForTower(tower, 2));

    const QPointF panelCenter = tower->terrain()
                                    ? tower->terrain()->pos()
                                    : tower->sceneBoundingRect().center();
    m_updatePanleLayer->setPos(panelCenter);
    m_updatePanleLayer->setZValue(650);


    m_scene->addItem(m_updatePanleLayer);

    connect(m_updatePanleLayer, &UpdatePanleLayer::sellRequested,
            this, &BaseMap::onSellRequested);

    connect(m_updatePanleLayer, &UpdatePanleLayer::upgradeRequested,
            this, &BaseMap::onUpgradeRequested);

    connect(m_updatePanleLayer, &UpdatePanleLayer::advancedUpgradeRequested,
            this, &BaseMap::onAdvancedUpgradeRequested);

    connect(m_updatePanleLayer, &UpdatePanleLayer::rallyRequested,
            this, &BaseMap::onRallyRequested);

    showMessage("Selected tower.");
}


void BaseMap::onRallyRequested(BaseTower *tower)
{
    if (isGameOver() || isPaused()) {
        return;
    }

    BaseBarracksTower *barracksTower = dynamic_cast<BaseBarracksTower *>(tower);
    NecromancerTower *necromancerTower = dynamic_cast<NecromancerTower *>(tower);
    MechsTower *mechsTower = dynamic_cast<MechsTower *>(tower);

    if (!barracksTower && !necromancerTower && !mechsTower) {
        showMessage("Only barracks, necromancer and mecha towers can set rally points.");
        return;
    }

    beginRallyPointPlacement(tower);
}

void BaseMap::beginRallyPointPlacement(BaseTower *tower)
{
    if (!tower || !m_scene) {
        return;
    }

    closeTowerPanleLayer();
    closeUpdatePanleLayer();
    cancelRallyPointPlacement();
    closePauseMenu();

    m_rallyTower = tower;

    QPointF center = tower->scenePos();
    if (tower->terrain()) {
        center = tower->terrain()->pos();
    }

    const QPixmap circlePixmap = createRallyCirclePixmap();
    m_rallyCircleItem = new QGraphicsPixmapItem(circlePixmap);
    m_rallyCircleItem->setOffset(-circlePixmap.width() / 2.0,
                                 -circlePixmap.height() / 2.0);
    m_rallyCircleItem->setPos(center);
    m_rallyCircleItem->setOpacity(0.78);
    m_rallyCircleItem->setTransformationMode(Qt::FastTransformation);
    m_rallyCircleItem->setAcceptedMouseButtons(Qt::NoButton);
    m_rallyCircleItem->setZValue(640);
    m_scene->addItem(m_rallyCircleItem);

    showMessage("Choose a road point inside the rally range.");
}

void BaseMap::cancelRallyPointPlacement()
{
    m_rallyTower = nullptr;

    if (!m_rallyCircleItem) {
        return;
    }

    QGraphicsPixmapItem *circleItem = m_rallyCircleItem;
    m_rallyCircleItem = nullptr;

    if (m_scene && circleItem->scene() == m_scene) {
        m_scene->removeItem(circleItem);
    }

    delete circleItem;
}

bool BaseMap::handleRallyPointClick(const QPointF &scenePoint)
{
    if (!m_rallyTower) {
        return false;
    }

    QPointF roadPoint;
    const bool valid = resolveRallyPointOnRoad(scenePoint, &roadPoint);

    showRallyFeedback(valid ? roadPoint : scenePoint, valid);

    if (!valid) {
        showMessage("Invalid rally point. Choose a road point inside the rally range.");
        return true;
    }

    if (BaseBarracksTower *barracksTower = dynamic_cast<BaseBarracksTower *>(m_rallyTower)) {
        barracksTower->setRallyPointScenePositions(rallyStandPointsOnRoad(roadPoint));
        SoundManager::playRallyPointPlaced();
        cancelRallyPointPlacement();
        showMessage("Barracks rally point set on road.");
        return true;
    }

    if (NecromancerTower *necromancerTower = dynamic_cast<NecromancerTower *>(m_rallyTower)) {
        necromancerTower->setRallyPoint(roadPoint);
        SoundManager::playRallyPointPlaced();
        cancelRallyPointPlacement();
        showMessage("Death Knight rally point set on road.");
        return true;
    }

    if (MechsTower *mechsTower = dynamic_cast<MechsTower *>(m_rallyTower)) {
        mechsTower->setRallyPoint(roadPoint);
        SoundManager::playRallyPointPlaced();
        cancelRallyPointPlacement();
        showMessage("Mecha rally point set on road.");
        return true;
    }

    cancelRallyPointPlacement();
    return true;
}

bool BaseMap::resolveRallyPointOnRoad(const QPointF &scenePoint, QPointF *roadPoint) const
{
    if (!m_rallyTower) {
        return false;
    }

    QPointF center = m_rallyTower->scenePos();
    if (m_rallyTower->terrain()) {
        center = m_rallyTower->terrain()->pos();
    }

    qreal roadDistance = 0.0;
    const QPointF nearestRoadPoint = nearestPointOnRoad(scenePoint, &roadDistance);




    constexpr qreal kMaxClickDistanceFromRoad = 45.0;
    if (roadDistance > kMaxClickDistanceFromRoad) {
        return false;
    }

    const qreal distanceFromTower = QLineF(center, nearestRoadPoint).length();
    const qreal rallyScope = m_rallyTower ? m_rallyTower->scope() : 160.0;

    if (distanceFromTower > rallyScope) {
        return false;
    }

    if (roadPoint) {
        *roadPoint = nearestRoadPoint;
    }

    return true;
}

QPointF BaseMap::nearestPointOnRoad(const QPointF &scenePoint, qreal *distance) const
{
    QPointF nearestPoint = scenePoint;
    qreal nearestDistance = std::numeric_limits<qreal>::max();

    for (const QVector<QVector<QPointF>> &roadPaths : m_paths) {
        for (const QVector<QPointF> &path : roadPaths) {
            if (path.isEmpty()) {
                continue;
            }

            if (path.size() == 1) {
                const qreal candidateDistance = QLineF(scenePoint, path.first()).length();
                if (candidateDistance < nearestDistance) {
                    nearestDistance = candidateDistance;
                    nearestPoint = path.first();
                }
                continue;
            }

            for (int i = 1; i < path.size(); ++i) {
                const QPointF candidate = closestPointOnSegment(scenePoint,
                                                                path.at(i - 1),
                                                                path.at(i));
                const qreal candidateDistance = QLineF(scenePoint, candidate).length();

                if (candidateDistance < nearestDistance) {
                    nearestDistance = candidateDistance;
                    nearestPoint = candidate;
                }
            }
        }
    }

    if (distance) {
        *distance = nearestDistance;
    }

    return nearestPoint;
}

QPointF BaseMap::nearestPointOnRoadInRallyRing(const QPointF &center) const
{
    QPointF bestPoint = nearestPointOnRoad(center);
    qreal bestDistanceToCenter = std::numeric_limits<qreal>::max();

    for (const QVector<QVector<QPointF>> &roadPaths : m_paths) {
        for (const QVector<QPointF> &path : roadPaths) {
            for (int i = 1; i < path.size(); ++i) {
                const QPointF start = path.at(i - 1);
                const QPointF end = path.at(i);
                const qreal segmentLength = QLineF(start, end).length();
                const int samples = qMax(1, qCeil(segmentLength / 12.0));

                for (int sample = 0; sample <= samples; ++sample) {
                    const qreal t = static_cast<qreal>(sample) / samples;
                    const QPointF candidate = start + (end - start) * t;
                    const qreal distanceToCenter = QLineF(center, candidate).length();

                    if (distanceToCenter <= 160.0
                        && distanceToCenter < bestDistanceToCenter) {
                        bestDistanceToCenter = distanceToCenter;
                        bestPoint = candidate;
                    }
                }
            }
        }
    }

    return bestPoint;
}

QVector<QPointF> BaseMap::rallyStandPointsOnRoad(const QPointF &rallyPoint) const
{
    const QVector<QPointF> referenceOffsets = {
        QPointF(20.0, 20.0),
        QPointF(-20.0, 20.0),
        QPointF(0.0, -20.0)
    };

    QVector<QPointF> standPoints;
    standPoints.reserve(referenceOffsets.size());

    for (const QPointF &offset : referenceOffsets) {
        qreal distance = 0.0;
        QPointF standPoint = nearestPointOnRoad(rallyPoint + offset, &distance);

        if (distance > 65.0) {
            standPoint = rallyPoint;
        }

        standPoints.push_back(standPoint);
    }

    return standPoints;
}

void BaseMap::initializeBarracksRoadRallyPoint(BaseBarracksTower *tower)
{
    if (!tower) {
        return;
    }

    QPointF center = tower->scenePos();
    if (tower->terrain()) {
        center = tower->terrain()->pos();
    }

    const QPointF rallyPoint = nearestPointOnRoadInRallyRing(center);
    tower->setRallyPointScenePositions(rallyStandPointsOnRoad(rallyPoint), false);
}

void BaseMap::showRallyFeedback(const QPointF &scenePoint, bool valid)
{
    if (!m_scene) {
        return;
    }

    if (valid && AnimationManager::instance()->contains(QStringLiteral("rally_flag"))) {
        EffectAnimationItem *feedback = new EffectAnimationItem(QStringLiteral("rally_flag"));
        if (feedback->isValid()) {
            feedback->setPos(scenePoint);
            feedback->setZValue(900);
            m_scene->addItem(feedback);
            feedback->start(true);
            return;
        }

        delete feedback;
    }

    const QString frameName = valid
                                  ? QStringLiteral("rally_feedback_0015.png")
                                  : QStringLiteral("error_feedback_0001.png");

    QPixmap pixmap;
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    if (cache->contains(frameName)) {
        pixmap = cache->frame(frameName);
    }

    if (pixmap.isNull()) {
        pixmap = QPixmap(valid ? QSize(50, 50) : QSize(42, 42));
        pixmap.fill(Qt::transparent);

        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(valid ? QColor(255, 220, 60) : QColor(220, 40, 30), 5));

        if (valid) {
            painter.drawEllipse(QRectF(6, 6, pixmap.width() - 12, pixmap.height() - 12));
            painter.drawLine(QPointF(pixmap.width() / 2.0, 10.0),
                             QPointF(pixmap.width() / 2.0, pixmap.height() - 10.0));
        } else {
            painter.drawLine(QPointF(8, 8),
                             QPointF(pixmap.width() - 8, pixmap.height() - 8));
            painter.drawLine(QPointF(pixmap.width() - 8, 8),
                             QPointF(8, pixmap.height() - 8));
        }
    }

    QGraphicsPixmapItem *feedback = new QGraphicsPixmapItem(pixmap);
    feedback->setOffset(-pixmap.width() / 2.0,
                        -pixmap.height() / 2.0);
    feedback->setPos(scenePoint);
    feedback->setZValue(900);
    feedback->setTransformationMode(Qt::FastTransformation);
    m_scene->addItem(feedback);

    QTimer::singleShot(valid ? 800 : 600, this, [this, feedback]() {
        if (m_scene && feedback->scene() == m_scene) {
            m_scene->removeItem(feedback);
        }

        delete feedback;
    });
}

QPixmap BaseMap::createRallyCirclePixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(QStringLiteral("rally_circle.png"))) {
        const QPixmap quarterPixmap = cache->frame(QStringLiteral("rally_circle.png"));
        const QPixmap circlePixmap = createReferenceFourQuadrantCirclePixmap(quarterPixmap);

        if (!circlePixmap.isNull()) {
            return circlePixmap;
        }
    }

    return createFallbackRallyCirclePixmap();
}



void BaseMap::onSellRequested(BaseTower *tower)
{
    if (isGameOver() || isPaused()) {
        return;
    }

    if (!tower) {
        return;
    }

    const int refund = tower->buildMoney() / 2;

    GameManager::instance()->addGold(refund);

    closeUpdatePanleLayer();

    tower->sellTower();

    showMessage(QString("Sold tower. Gold +%1.").arg(refund));
}

void BaseMap::closeUpdatePanleLayer()
{
    if (!m_updatePanleLayer) {
        return;
    }

    UpdatePanleLayer *layer = m_updatePanleLayer;
    m_updatePanleLayer = nullptr;

    if (m_scene && layer->scene() == m_scene) {
        m_scene->removeItem(layer);
    }

    layer->deleteLater();
}

void BaseMap::connectTowerSignals(BaseTower *tower)
{
    if (!tower) {
        return;
    }

    connect(tower, &BaseTower::clicked,
            this, &BaseMap::onTowerClicked);

    connect(tower, &BaseTower::sold, this, [this](BaseTower *soldTower) {
        if (!soldTower) {
            return;
        }

        Terrain *terrain = soldTower->terrain();

        if (terrain) {
            terrain->setHasTower(false);
            terrain->show();
        }
    });

    connect(tower, &BaseTower::buildFinished,
            this, [this](BaseTower *builtTower) {
                if (!builtTower) {
                    return;
                }

                if (BaseBarracksTower *barracksTower = dynamic_cast<BaseBarracksTower *>(builtTower)) {
                    initializeBarracksRoadRallyPoint(barracksTower);
                }

                showMessage(QString("Tower Lv%1 construction complete.")
                                .arg(builtTower->level()));
            });
}


bool BaseMap::canUpgradeTower(BaseTower *tower) const
{
    if (!tower || isPaused() || !tower->isBuilt()) {
        return false;
    }

    switch (tower->towerType()) {
    case TowerType::ArcherLevel1:
    case TowerType::MageLevel1:
    case TowerType::ArtilleryLevel1:
    case TowerType::BarracksLevel1:
        return levelId() >= 1;

    case TowerType::ArcherLevel2:
    case TowerType::MageLevel2:
    case TowerType::ArtilleryLevel2:
    case TowerType::BarracksLevel2:
        return levelId() >= 2;

    case TowerType::ArcherLevel3:
    case TowerType::MageLevel3:
    case TowerType::ArtilleryLevel3:
    case TowerType::BarracksLevel3:
        return levelId() >= 5;

    default:
        return false;
    }
}

bool BaseMap::isAdvancedChoiceTower(BaseTower *tower) const
{
    if (!tower) {
        return false;
    }

    switch (tower->towerType()) {
    case TowerType::ArcherLevel3:
    case TowerType::MageLevel3:
    case TowerType::ArtilleryLevel3:
    case TowerType::BarracksLevel3:
        return true;
    default:
        return false;
    }
}

int BaseMap::advancedIconForTower(BaseTower *tower, int branch) const
{
    if (!isAdvancedChoiceTower(tower) || levelId() < 5) {
        return 0;
    }

    switch (tower->towerType()) {
    case TowerType::MageLevel3:
        return branch == 1 ? 21 : 22;
    case TowerType::BarracksLevel3:
        return branch == 1 ? 24 : 23;
    case TowerType::ArcherLevel3:
        return branch == 1 ? 25 : 26;
    case TowerType::ArtilleryLevel3:
        return branch == 1 ? 27 : 28;
    default:
        return 0;
    }
}

BaseTower *BaseMap::createUpgradedTower(BaseTower *tower, int branch) const
{
    if (!tower) {
        return nullptr;
    }

    switch (tower->towerType()) {
    case TowerType::ArcherLevel1:
        return new ArcherTowerLv2();
    case TowerType::ArcherLevel2:
        return new ArcherTowerLv3();
    case TowerType::ArcherLevel3:
        if (branch == 1) {
            return new CrossbowHunterTower();
        }
        if (branch == 2) {
            return new TotemTower();
        }
        return nullptr;

    case TowerType::MageLevel1:
        return new MageTowerLv2();
    case TowerType::MageLevel2:
        return new MageTowerLv3();
    case TowerType::MageLevel3:
        if (branch == 1) {
            return new NecromancerTower();
        }
        if (branch == 2) {
            return new ArchMageTower();
        }
        return nullptr;

    case TowerType::ArtilleryLevel1:
        return new ArtilleryTowerLv2();
    case TowerType::ArtilleryLevel2:
        return new ArtilleryTowerLv3();
    case TowerType::ArtilleryLevel3:
        if (branch == 1) {
            return new EarthquakeTower();
        }
        if (branch == 2) {
            return new MechsTower();
        }
        return nullptr;

    case TowerType::BarracksLevel1:
        return new BarracksTowerLv2();
    case TowerType::BarracksLevel2:
        return new BarracksTowerLv3();
    case TowerType::BarracksLevel3:
        if (branch == 1) {
            return new AssassinTower();
        }
        if (branch == 2) {
            return new TemplarTower();
        }
        return nullptr;

    default:
        return nullptr;
    }
}

void BaseMap::onUpgradeRequested(BaseTower *tower)
{
    if (isGameOver() || isPaused()) {
        return;
    }

    if (!tower || !m_scene) {
        return;
    }

    Terrain *terrain = tower->terrain();
    if (!terrain) {
        showMessage("Cannot upgrade tower: missing terrain.");
        return;
    }

    if (!canUpgradeTower(tower)) {
        showMessage("This tower cannot upgrade yet.");
        return;
    }

    BaseTower *upgradedTower = createUpgradedTower(tower);
    if (!upgradedTower) {
        showMessage("Next tower is not implemented yet.");
        return;
    }

    const int cost = tower->updateMoney();

    if (!GameManager::instance()->spendGold(cost)) {
        delete upgradedTower;
        showMessage(QString("Not enough gold to upgrade. Need %1.").arg(cost));
        return;
    }

    const QVector<QPointF> oldRallyPoints =
        dynamic_cast<BaseBarracksTower *>(tower)
            ? dynamic_cast<BaseBarracksTower *>(tower)->rallyPointScenePositions()
            : QVector<QPointF>();

    closeUpdatePanleLayer();

    upgradedTower->setTerrain(terrain);
    upgradedTower->setPos(tower->pos());
    upgradedTower->setZValue(tower->zValue());

    m_scene->addItem(upgradedTower);
    connectTowerSignals(upgradedTower);
    upgradedTower->activateImmediately();

    if (!oldRallyPoints.isEmpty()) {
        if (BaseBarracksTower *upgradedBarracks = dynamic_cast<BaseBarracksTower *>(upgradedTower)) {
            upgradedBarracks->setRallyPointScenePositions(oldRallyPoints, false);
        }
    }

    tower->removeTower();

    showMessage(QString("Upgraded tower. Gold -%1.").arg(cost));


}

void BaseMap::onAdvancedUpgradeRequested(BaseTower *tower, int branch)
{
    if (isGameOver() || isPaused()) {
        return;
    }

    if (!tower || !m_scene || !isAdvancedChoiceTower(tower)) {
        return;
    }

    if (!canUpgradeTower(tower)) {
        showMessage("Advanced tower branches are not unlocked in this level.");
        return;
    }

    Terrain *terrain = tower->terrain();
    if (!terrain) {
        showMessage("Cannot upgrade tower: missing terrain.");
        return;
    }

    BaseTower *upgradedTower = createUpgradedTower(tower, branch);
    if (!upgradedTower) {
        showMessage("Advanced tower branch is unavailable.");
        return;
    }

    const int cost = tower->updateMoney();

    if (!GameManager::instance()->spendGold(cost)) {
        delete upgradedTower;
        showMessage(QString("Not enough gold to upgrade. Need %1.").arg(cost));
        return;
    }

    const QVector<QPointF> oldRallyPoints =
        dynamic_cast<BaseBarracksTower *>(tower)
            ? dynamic_cast<BaseBarracksTower *>(tower)->rallyPointScenePositions()
            : QVector<QPointF>();

    closeUpdatePanleLayer();

    upgradedTower->setTerrain(terrain);
    upgradedTower->setPos(tower->pos());
    upgradedTower->setZValue(tower->zValue());

    m_scene->addItem(upgradedTower);
    connectTowerSignals(upgradedTower);
    upgradedTower->activateImmediately();

    if (!oldRallyPoints.isEmpty()) {
        if (BaseBarracksTower *upgradedBarracks = dynamic_cast<BaseBarracksTower *>(upgradedTower)) {
            upgradedBarracks->setRallyPointScenePositions(oldRallyPoints, false);
        }
    }

    tower->removeTower();

    QString towerName;
    switch (upgradedTower->towerType()) {
    case TowerType::CrossbowHunter:
        towerName = QStringLiteral("Crossbow Hunter");
        break;
    case TowerType::TotemTower:
        towerName = QStringLiteral("Totem Tower");
        break;
    case TowerType::NecromancerTower:
        towerName = QStringLiteral("Necromancer Tower");
        break;
    case TowerType::ArchMageTower:
        towerName = QStringLiteral("Archmage Tower");
        break;
    case TowerType::EarthquakeTower:
        towerName = QStringLiteral("DWAARP");
        break;
    case TowerType::MechsTower:
        towerName = QStringLiteral("Battle-Mecha");
        break;
    case TowerType::AssassinTower:
        towerName = QStringLiteral("Assassin Guild");
        break;
    case TowerType::TemplarTower:
        towerName = QStringLiteral("Royal Knights");
        break;
    default:
        towerName = QStringLiteral("Advanced Tower");
        break;
    }
    showMessage(QString("Built %1. Gold -%2.").arg(towerName).arg(cost));
}

