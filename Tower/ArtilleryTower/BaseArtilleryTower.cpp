#include "Tower/ArtilleryTower/BaseArtilleryTower.h"

#include "Bullet/Bomb.h"
#include "Data/AnimationManager.h"
#include "Data/SpriteFrameCache.h"
#include "Monster/BaseMonster.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>
#include <QTimer>

BaseArtilleryTower::BaseArtilleryTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_towerBase(nullptr),
      m_leftShooter(nullptr),
      m_rightShooter(nullptr),
      m_barrel(nullptr),
      m_smoke(nullptr),
      m_c4(nullptr),
      m_topLayer(nullptr),
      m_isReady(true),
      m_towerBaseAnimationTimer(nullptr),
      m_leftShooterAnimationTimer(nullptr),
      m_rightShooterAnimationTimer(nullptr),
      m_barrelAnimationTimer(nullptr),
      m_smokeAnimationTimer(nullptr),
      m_c4AnimationTimer(nullptr)
{
}

BaseArtilleryTower::~BaseArtilleryTower()
{
    stopAllLayerAnimations();
}

void BaseArtilleryTower::setupArtilleryTowerVisual()
{
    const QPixmap transparentPixmap = createTransparentTowerPixmap();

    setPixmap(transparentPixmap);
    setOffset(-transparentPixmap.width() / 2.0,
              -transparentPixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);


    setShapeMode(QGraphicsPixmapItem::BoundingRectShape);

    createLayerItems();
    resetAllLayersToIdle();
}

bool BaseArtilleryTower::canAttackMonster(BaseMonster *monster) const
{


    return BaseTower::canAttackMonster(monster) &&
           monster && monster->canBeBlockedBySoldier();
}

void BaseArtilleryTower::attackMonster(BaseMonster *monster)
{
    if (isPaused() || !monster || !scene() || !m_isReady) {
        return;
    }

    m_isReady = false;

    const QPointF targetScenePos = monster->centerPos();

    fireAnimation();
    fire(targetScenePos);


    QTimer::singleShot(1000, this, [this]() {
        if (!isPaused()) {
            filledAnimation();
        } else {
            m_isReady = true;
        }
    });
}

Bomb *BaseArtilleryTower::createArtilleryBomb() const
{
    Bomb *bomb = new Bomb(level());
    bomb->setMaxForce(force());
    return bomb;
}

QPointF BaseArtilleryTower::bombStartLocalPos() const
{
    return QPointF(0.0, -34.0);
}

void BaseArtilleryTower::createLayerItems()
{
    if (!m_towerBase) {
        m_towerBase = new QGraphicsPixmapItem(this);
    }

    if (!m_leftShooter) {
        m_leftShooter = new QGraphicsPixmapItem(this);
    }

    if (!m_rightShooter) {
        m_rightShooter = new QGraphicsPixmapItem(this);
    }

    if (!m_barrel) {
        m_barrel = new QGraphicsPixmapItem(this);
    }

    if (!m_smoke) {
        m_smoke = new QGraphicsPixmapItem(this);
    }

    if (!m_c4) {
        m_c4 = new QGraphicsPixmapItem(this);
    }

    if (!m_topLayer) {
        m_topLayer = new QGraphicsPixmapItem(this);
    }

    const QList<QGraphicsPixmapItem *> layers = {
        m_towerBase,
        m_leftShooter,
        m_rightShooter,
        m_barrel,
        m_smoke,
        m_c4,
        m_topLayer
    };

    for (int i = 0; i < layers.size(); ++i) {
        QGraphicsPixmapItem *layer = layers.at(i);
        layer->setTransformationMode(Qt::SmoothTransformation);
        layer->setPos(0.0, 0.0);
        layer->setZValue(i + 1);
    }
}

void BaseArtilleryTower::resetAllLayersToIdle()
{
    applyLayerFrame(m_towerBase, createLayerPixmap(1));
    applyLayerFrame(m_leftShooter, createLayerPixmap(2));
    applyLayerFrame(m_rightShooter, createLayerPixmap(3));
    applyLayerFrame(m_barrel, createLayerPixmap(4));
    applyLayerFrame(m_smoke, createLayerPixmap(5));
    applyLayerFrame(m_c4, createLayerPixmap(6));
    applyLayerFrame(m_topLayer, createLayerPixmap(7));
}

QString BaseArtilleryTower::layerFrameName(int layer, int frame) const
{
    return QString("tower_artillery_lvl%1_layer%2_%3.png")
        .arg(level())
        .arg(layer)
        .arg(frame, 4, 10, QLatin1Char('0'));
}

QString BaseArtilleryTower::animationName(const QString &suffix) const
{
    return QString("level%1_Artillery_%2")
        .arg(level())
        .arg(suffix);
}

QPixmap BaseArtilleryTower::createLayerPixmap(int layer, int frame) const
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

QPixmap BaseArtilleryTower::createFallbackLayerPixmap(int layer) const
{
    QPixmap pixmap(84, 84);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    switch (layer) {
    case 1:
        painter.setBrush(QBrush(QColor(120, 80, 55)));
        painter.setPen(QPen(QColor(55, 35, 25), 3));
        painter.drawRoundedRect(QRectF(18, 46, 48, 24), 7, 7);
        break;
    case 2:
        painter.setBrush(QBrush(QColor(90, 65, 45)));
        painter.setPen(QPen(QColor(45, 30, 20), 2));
        painter.drawEllipse(QRectF(19, 30, 18, 18));
        break;
    case 3:
        painter.setBrush(QBrush(QColor(90, 65, 45)));
        painter.setPen(QPen(QColor(45, 30, 20), 2));
        painter.drawEllipse(QRectF(47, 30, 18, 18));
        break;
    case 4:
        painter.setBrush(QBrush(QColor(70, 70, 70)));
        painter.setPen(QPen(QColor(30, 30, 30), 3));
        painter.drawRoundedRect(QRectF(32, 20, 20, 34), 5, 5);
        break;
    case 5:
        painter.setBrush(QBrush(QColor(210, 210, 210, 130)));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QRectF(29, 12, 26, 18));
        break;
    case 6:
        painter.setBrush(QBrush(QColor(45, 45, 45)));
        painter.setPen(QPen(QColor(20, 20, 20), 2));
        painter.drawEllipse(QRectF(36, 36, 12, 12));
        break;
    case 7:
        painter.setBrush(QBrush(QColor(150, 105, 65)));
        painter.setPen(QPen(QColor(70, 45, 30), 2));
        painter.drawRoundedRect(QRectF(24, 52, 36, 14), 5, 5);
        break;
    default:
        break;
    }

    return pixmap;
}

QPixmap BaseArtilleryTower::createTransparentTowerPixmap() const
{
    QPixmap pixmap(96, 96);
    pixmap.fill(Qt::transparent);
    return pixmap;
}

void BaseArtilleryTower::applyLayerFrame(QGraphicsPixmapItem *layerItem,
                                         const QPixmap &sourcePixmap)
{
    if (!layerItem || sourcePixmap.isNull()) {
        return;
    }

    layerItem->setPixmap(sourcePixmap);
    layerItem->setOffset(-sourcePixmap.width() / 2.0,
                         -sourcePixmap.height() / 2.0);
}

void BaseArtilleryTower::playLayerAnimation(QGraphicsPixmapItem *layerItem,
                                            QPointer<QTimer> &timerPointer,
                                            const QString &animationName,
                                            const QString &idleFrameName)
{
    if (!layerItem) {
        return;
    }

    stopLayerAnimation(timerPointer);

    const AnimationClip *clip =
        AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    timerPointer = timer;
    QPointer<QTimer> *timerPointerAddress = &timerPointer;

    int *frameIndex = new int(0);

    applyLayerFrame(layerItem, frames.at(*frameIndex));

    connect(timer, &QTimer::timeout,
            this,
            [this,
             layerItem,
             frames,
             frameIndex,
             timer,
             timerPointerAddress,
             idleFrameName]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    SpriteFrameCache *cache = SpriteFrameCache::instance();

                    if (!idleFrameName.isEmpty() && cache->contains(idleFrameName)) {
                        const QPixmap idlePixmap = cache->frame(idleFrameName);

                        if (!idlePixmap.isNull()) {
                            applyLayerFrame(layerItem, idlePixmap);
                        }
                    }

                    if (*timerPointerAddress == timer) {
                        *timerPointerAddress = nullptr;
                    }

                    timer->stop();
                    timer->deleteLater();
                    delete frameIndex;
                    return;
                }

                applyLayerFrame(layerItem, frames.at(*frameIndex));
            });

    timer->start();
}

void BaseArtilleryTower::stopLayerAnimation(QPointer<QTimer> &timerPointer)
{
    if (!timerPointer) {
        return;
    }

    timerPointer->stop();
    timerPointer->deleteLater();
    timerPointer = nullptr;
}

void BaseArtilleryTower::stopAllLayerAnimations()
{
    stopLayerAnimation(m_towerBaseAnimationTimer);
    stopLayerAnimation(m_leftShooterAnimationTimer);
    stopLayerAnimation(m_rightShooterAnimationTimer);
    stopLayerAnimation(m_barrelAnimationTimer);
    stopLayerAnimation(m_smokeAnimationTimer);
    stopLayerAnimation(m_c4AnimationTimer);
}

void BaseArtilleryTower::fireAnimation()
{
    playLayerAnimation(m_leftShooter,
                       m_leftShooterAnimationTimer,
                       animationName("leftShooter_hold"),
                       layerFrameName(2));

    playLayerAnimation(m_towerBase,
                       m_towerBaseAnimationTimer,
                       animationName("towerBase"),
                       layerFrameName(1));

    playLayerAnimation(m_barrel,
                       m_barrelAnimationTimer,
                       animationName("barrel"),
                       layerFrameName(4));

    playLayerAnimation(m_rightShooter,
                       m_rightShooterAnimationTimer,
                       animationName("rightShooter"),
                       layerFrameName(3));

    playLayerAnimation(m_smoke,
                       m_smokeAnimationTimer,
                       animationName("smoke"),
                       layerFrameName(5));
}

void BaseArtilleryTower::fire(const QPointF &targetScenePos)
{
    if (!scene()) {
        return;
    }

    Bomb *bomb = createArtilleryBomb();
    const QPointF startScenePos = mapToScene(bombStartLocalPos());

    bomb->setBezierPath(startScenePos,
                        targetScenePos,
                        1000);
    bomb->setZValue(95);

    scene()->addItem(bomb);
    bomb->shoot();
}

void BaseArtilleryTower::filledAnimation()
{
    playLayerAnimation(m_leftShooter,
                       m_leftShooterAnimationTimer,
                       animationName("leftShooter_throw"),
                       layerFrameName(2));

    playLayerAnimation(m_c4,
                       m_c4AnimationTimer,
                       animationName("c4"),
                       layerFrameName(6));

    m_isReady = true;
}
