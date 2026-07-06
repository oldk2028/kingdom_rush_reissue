#include "Tower/BarracksTower/BaseBarracksTower.h"

#include "Data/AnimationManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"
#include "Soldier/BarrackSoldier.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsPixmapItem>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>

namespace
{
constexpr int kCureIntervalMs = 10000;
}

BaseBarracksTower::BaseBarracksTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_barracksTerrain(nullptr),
      m_towerBase(nullptr),
      m_door(nullptr),
      m_soldiersInitialized(false),
      m_cureTimerWasActiveBeforePause(false),
      m_doorAnimationTimer(nullptr)
{
    connect(&m_cureTimer, &QTimer::timeout,
            this, &BaseBarracksTower::cureSoldiers);
}

BaseBarracksTower::~BaseBarracksTower()
{
    m_cureTimer.stop();
    stopDoorAnimation();
    cleanupSoldiers();
}

void BaseBarracksTower::setupBarracksTowerVisual()
{
    const QPixmap transparentPixmap = createTransparentTowerPixmap();

    setPixmap(transparentPixmap);
    setOffset(-transparentPixmap.width() / 2.0,
              -transparentPixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setShapeMode(QGraphicsPixmapItem::BoundingRectShape);

    createLayerItems();
    resetLayersToIdle();
}

void BaseBarracksTower::activateImmediately()
{
    BaseTower::activateImmediately();

    if (!m_soldiersInitialized) {
        initSoldiers();
    }

    playDoorOpenAnimation();

    if (!isPaused() && !m_cureTimer.isActive()) {
        m_cureTimer.start(kCureIntervalMs);
    }
}

void BaseBarracksTower::removeTower()
{
    m_cureTimer.stop();
    stopDoorAnimation();
    cleanupSoldiers();

    BaseTower::removeTower();
}

void BaseBarracksTower::setPaused(bool paused)
{
    if (paused == isPaused()) {
        return;
    }

    if (paused) {
        m_cureTimerWasActiveBeforePause = m_cureTimer.isActive();
        m_cureTimer.stop();
        stopDoorAnimation();
    }

    BaseTower::setPaused(paused);

    for (const QPointer<BarrackSoldier> &soldierPointer : m_soldiers) {
        if (BarrackSoldier *soldier = soldierPointer.data()) {
            soldier->setPaused(paused);
        }
    }

    if (!paused && m_soldiersInitialized && m_cureTimerWasActiveBeforePause && !m_cureTimer.isActive()) {
        m_cureTimer.start(kCureIntervalMs);
    }
}

void BaseBarracksTower::setRallyPoint(const QPointF &scenePoint)
{





    const QVector<QPointF> scenePositions = {
        scenePoint + QPointF(20.0, 20.0),
        scenePoint + QPointF(-20.0, 20.0),
        scenePoint + QPointF(0.0, -20.0)
    };

    setRallyPointScenePositions(scenePositions);
}

void BaseBarracksTower::setRallyPointScenePositions(const QVector<QPointF> &scenePositions, bool playMoveSound)
{
    if (!m_soldiersInitialized || m_soldiers.isEmpty()) {
        return;
    }

    if (scenePositions.isEmpty()) {
        return;
    }

    m_soldierHomeLocations.clear();
    m_soldierHomeLocations.reserve(scenePositions.size());

    for (const QPointF &scenePosition : scenePositions) {
        m_soldierHomeLocations.push_back(mapFromScene(scenePosition));
    }

    if (playMoveSound) {
        SoundManager::playBarrackMove();
    }

    for (int i = 0; i < m_soldierHomeLocations.size() && i < m_soldiers.size(); ++i) {
        BarrackSoldier *soldier = m_soldiers.at(i).data();

        if (soldier && !soldier->isDead()) {
            soldier->runToLocation(m_soldierHomeLocations.at(i));
        }
    }
}

QVector<QPointF> BaseBarracksTower::rallyPointScenePositions() const
{
    QVector<QPointF> scenePositions;
    scenePositions.reserve(m_soldierHomeLocations.size());

    for (const QPointF &localPoint : m_soldierHomeLocations) {
        scenePositions.push_back(mapToScene(localPoint));
    }

    return scenePositions;
}

void BaseBarracksTower::attackMonster(BaseMonster *monster)
{
    Q_UNUSED(monster);

}

QVector<QPointF> BaseBarracksTower::soldierLocalLocations() const
{



    return {
        QPointF(40.0, 30.0),
        QPointF(-40.0, 30.0),
        QPointF(0.0, 40.0)
    };
}

void BaseBarracksTower::cureSoldiers()
{
    for (int i = 0; i < m_soldierHomeLocations.size(); ++i) {
        BarrackSoldier *soldier = (i < m_soldiers.size())
                                      ? m_soldiers.at(i).data()
                                      : nullptr;

        if (!soldier || soldier->isDead()) {
            if (soldier) {
                soldier->removeSoldier();
            }

            respawnSoldier(i, m_soldierHomeLocations.at(i));
            playDoorOpenAnimation();
            continue;
        }

        if (soldier->isWaiting()) {
            soldier->healToFull();
        }
    }
}

void BaseBarracksTower::createLayerItems()
{
    if (!m_barracksTerrain) {
        m_barracksTerrain = new QGraphicsPixmapItem(this);
    }

    if (!m_towerBase) {
        m_towerBase = new QGraphicsPixmapItem(this);
    }

    if (!m_door) {
        m_door = new QGraphicsPixmapItem(this);
    }

    m_barracksTerrain->setTransformationMode(Qt::SmoothTransformation);
    m_barracksTerrain->setZValue(-1);
    m_barracksTerrain->setPos(0.0, 18.0);

    m_towerBase->setTransformationMode(Qt::SmoothTransformation);
    m_towerBase->setZValue(1);
    m_towerBase->setPos(0.0, 0.0);

    m_door->setTransformationMode(Qt::SmoothTransformation);
    m_door->setZValue(2);
    m_door->setPos(0.0, 0.0);
}

void BaseBarracksTower::resetLayersToIdle()
{
    applyLayerFrame(m_barracksTerrain, createBarracksTerrainPixmap());
    applyLayerFrame(m_towerBase, createLayerPixmap(1));
    applyLayerFrame(m_door, createLayerPixmap(2));
}

void BaseBarracksTower::initSoldiers()
{
    m_soldiersInitialized = true;
    m_soldierHomeLocations = soldierLocalLocations();
    m_soldiers.resize(m_soldierHomeLocations.size());

    for (int i = 0; i < m_soldierHomeLocations.size(); ++i) {
        respawnSoldier(i, m_soldierHomeLocations.at(i));
    }
}

void BaseBarracksTower::cleanupSoldiers()
{
    for (const QPointer<BarrackSoldier> &soldierPointer : m_soldiers) {
        BarrackSoldier *soldier = soldierPointer.data();

        if (soldier) {
            soldier->removeSoldier();
        }
    }

    m_soldiers.clear();
}

void BaseBarracksTower::respawnSoldier(int index, const QPointF &homeLocation)
{
    if (index < 0) {
        return;
    }

    if (index >= m_soldiers.size()) {
        m_soldiers.resize(index + 1);
    }

    BarrackSoldier *soldier = new BarrackSoldier(level(), this);


    soldier->setPos(QPointF(0.0, 0.0));
    soldier->setZValue(10 + index);
    soldier->runToLocation(homeLocation);
    if (isPaused()) {
        soldier->setPaused(true);
    }

    m_soldiers[index] = soldier;
}

QString BaseBarracksTower::layerFrameName(int layer, int frame) const
{
    if (towerType() == TowerType::AssassinTower) {
        return QString("tower_assasins_layer%1_%2.png")
            .arg(layer)
            .arg(frame, 4, 10, QLatin1Char('0'));
    }

    if (towerType() == TowerType::TemplarTower) {
        return QString("tower_templars_layer%1_%2.png")
            .arg(layer)
            .arg(frame, 4, 10, QLatin1Char('0'));
    }

    return QString("tower_barracks_lvl%1_layer%2_%3.png")
        .arg(level())
        .arg(layer)
        .arg(frame, 4, 10, QLatin1Char('0'));
}

QString BaseBarracksTower::openDoorAnimationName() const
{
    return QString("level%1_barracks_opendoor").arg(level());
}

QPixmap BaseBarracksTower::createLayerPixmap(int layer, int frame) const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString frameName = layerFrameName(layer, frame);
    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return createFallbackLayerPixmap(layer);
}

QPixmap BaseBarracksTower::createBarracksTerrainPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("terrain_barrack_0004.png")) {
        const QPixmap pixmap = cache->frame("terrain_barrack_0004.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    return createFallbackBarracksTerrainPixmap();
}

QPixmap BaseBarracksTower::createFallbackLayerPixmap(int layer) const
{
    QPixmap pixmap(86, 86);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    if (layer == 1) {
        painter.setBrush(QBrush(QColor(116, 78, 48)));
        painter.setPen(QPen(QColor(52, 34, 24), 3));
        painter.drawRoundedRect(QRectF(17, 38, 52, 32), 8, 8);

        painter.setBrush(QBrush(QColor(150, 108, 66)));
        painter.drawRoundedRect(QRectF(22, 23, 42, 24), 7, 7);

        painter.setPen(QPen(QColor(72, 45, 28), 4));
        painter.drawLine(QPointF(18, 38), QPointF(43, 16));
        painter.drawLine(QPointF(68, 38), QPointF(43, 16));
    } else {
        painter.setBrush(QBrush(QColor(74, 48, 30)));
        painter.setPen(QPen(QColor(34, 22, 16), 2));
        painter.drawRoundedRect(QRectF(35, 48, 16, 22), 3, 3);
    }

    return pixmap;
}

QPixmap BaseBarracksTower::createFallbackBarracksTerrainPixmap() const
{
    QPixmap pixmap(92, 42);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(128, 92, 54)));
    painter.setPen(QPen(QColor(70, 48, 30), 3));
    painter.drawEllipse(QRectF(5, 6, 82, 30));

    painter.setBrush(QBrush(QColor(90, 70, 42, 160)));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QRectF(18, 12, 56, 18));

    return pixmap;
}

QPixmap BaseBarracksTower::createTransparentTowerPixmap() const
{
    QPixmap pixmap(110, 112);
    pixmap.fill(Qt::transparent);
    return pixmap;
}

void BaseBarracksTower::applyLayerFrame(QGraphicsPixmapItem *layerItem,
                                        const QPixmap &sourcePixmap)
{
    if (!layerItem || sourcePixmap.isNull()) {
        return;
    }

    layerItem->setPixmap(sourcePixmap);
    layerItem->setOffset(-sourcePixmap.width() / 2.0,
                         -sourcePixmap.height() / 2.0);
}

void BaseBarracksTower::playDoorOpenAnimation()
{
    if (isPaused()) {
        return;
    }

    SoundManager::playBarrackOpendoor();

    if (!m_door) {
        return;
    }

    stopDoorAnimation();

    const AnimationClip *clip =
        AnimationManager::instance()->animation(openDoorAnimationName());

    if (!clip || !clip->isValid()) {
        applyLayerFrame(m_door, createLayerPixmap(2));
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    m_doorAnimationTimer = timer;

    int *frameIndex = new int(0);
    applyLayerFrame(m_door, frames.at(*frameIndex));

    connect(timer, &QTimer::timeout,
            this,
            [this, frames, frameIndex, timer]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    applyLayerFrame(m_door, createLayerPixmap(2));

                    if (m_doorAnimationTimer == timer) {
                        m_doorAnimationTimer = nullptr;
                    }

                    timer->stop();
                    timer->deleteLater();
                    delete frameIndex;
                    return;
                }

                applyLayerFrame(m_door, frames.at(*frameIndex));
            });

    timer->start();
}

void BaseBarracksTower::stopDoorAnimation()
{
    if (!m_doorAnimationTimer) {
        return;
    }

    m_doorAnimationTimer->stop();
    m_doorAnimationTimer->deleteLater();
    m_doorAnimationTimer = nullptr;
}
