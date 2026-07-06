#include "Tower/MageTower/BaseMageTower.h"

#include "Bullet/MageBolt.h"
#include "Data/AnimationManager.h"
#include "Data/SoundManager.h"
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

BaseMageTower::BaseMageTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_shooter(nullptr),
      m_towerAnimationTimer(nullptr),
      m_shooterAnimationTimer(nullptr)
{
}

BaseMageTower::~BaseMageTower()
{
    stopTowerAnimation();
    stopShooterAnimation();
}

void BaseMageTower::setupMageTowerVisual(const QPixmap &towerPixmap)
{
    applyTowerFrame(towerPixmap);
    setTransformationMode(Qt::SmoothTransformation);

    updateShooterVisual();
}

void BaseMageTower::updateShooterVisual()
{
    const QPixmap shooterPixmap = createShooterPixmap();

    if (!m_shooter) {
        m_shooter = new QGraphicsPixmapItem(this);
    }

    m_shooter->setPixmap(shooterPixmap);
    m_shooter->setOffset(-shooterPixmap.width() / 2.0,
                         -shooterPixmap.height() / 2.0);
    m_shooter->setTransformationMode(Qt::SmoothTransformation);
    m_shooter->setPos(shooterLocalPos());
    m_shooter->setZValue(3);
}

void BaseMageTower::attackMonster(BaseMonster *monster)
{
    if (!monster || !scene()) {
        return;
    }

    const QPointF boltScenePos = mapToScene(boltStartLocalPos());
    const QPointF targetScenePos = monster->centerPos();
    const bool targetAbove = targetScenePos.y() < boltScenePos.y();

    MageBolt *bolt = new MageBolt();
    bolt->setMaxForce(force());
    bolt->setTarget(monster);
    bolt->setZValue(90);



    bolt->setFixedPath(boltScenePos,
                       targetScenePos,
                       250);

    scene()->addItem(bolt);

    SoundManager::playMageTowerShot();
    playTowerAnimation(towerShineAnimationName());
    playShooterAnimation(shooterAnimationName(targetAbove));

    bolt->shoot();
}

QPointF BaseMageTower::shooterLocalPos() const
{
    return QPointF(3.0, -34.0);
}

QPointF BaseMageTower::boltStartLocalPos() const
{
    return QPointF(10.0, -45.0);
}

QPixmap BaseMageTower::createShooterPixmap() const
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains("mage_shooter_0001.png")) {
        const QPixmap pixmap = cache->frame("mage_shooter_0001.png");

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(22, 30);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QBrush(QColor(70, 70, 150)));
    painter.setPen(QPen(QColor(35, 25, 80), 2));
    painter.drawRoundedRect(QRectF(5, 10, 12, 16), 4, 4);

    painter.setBrush(QBrush(QColor(230, 205, 150)));
    painter.drawEllipse(QRectF(6, 3, 10, 10));

    painter.setPen(QPen(QColor(180, 180, 255), 2));
    painter.drawLine(QPointF(17, 9), QPointF(21, 2));

    return pixmap;
}

QString BaseMageTower::towerShineAnimationName() const
{
    return QString("level%1_mage_shine").arg(level());
}

QString BaseMageTower::shooterAnimationName(bool targetAbove) const
{
    return targetAbove ? "mage_shoot_up" : "mage_shoot_down";
}

QString BaseMageTower::towerIdleFrameName() const
{
    return QString("mage_lvl%1_0001.png").arg(level());
}

QString BaseMageTower::shooterIdleFrameName() const
{
    return "mage_shooter_0001.png";
}

void BaseMageTower::playTowerAnimation(const QString &animationName)
{
    stopTowerAnimation();

    const AnimationClip *clip =
        AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        resetTowerToIdle();
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    m_towerAnimationTimer = timer;

    int *frameIndex = new int(0);

    applyTowerFrame(frames.at(*frameIndex));

    connect(timer, &QTimer::timeout,
            this,
            [this, frames, frameIndex, timer]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    resetTowerToIdle();

                    if (m_towerAnimationTimer == timer) {
                        m_towerAnimationTimer = nullptr;
                    }

                    timer->stop();
                    timer->deleteLater();
                    delete frameIndex;
                    return;
                }

                applyTowerFrame(frames.at(*frameIndex));
            });

    timer->start();
}

void BaseMageTower::playShooterAnimation(const QString &animationName)
{
    if (!m_shooter) {
        return;
    }

    stopShooterAnimation();

    const AnimationClip *clip =
        AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        resetShooterToIdle();
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    m_shooterAnimationTimer = timer;

    int *frameIndex = new int(0);

    applyShooterFrame(frames.at(*frameIndex));

    connect(timer, &QTimer::timeout,
            this,
            [this, frames, frameIndex, timer]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    resetShooterToIdle();

                    if (m_shooterAnimationTimer == timer) {
                        m_shooterAnimationTimer = nullptr;
                    }

                    timer->stop();
                    timer->deleteLater();
                    delete frameIndex;
                    return;
                }

                applyShooterFrame(frames.at(*frameIndex));
            });

    timer->start();
}

void BaseMageTower::applyTowerFrame(const QPixmap &sourcePixmap)
{
    if (sourcePixmap.isNull()) {
        return;
    }

    setPixmap(sourcePixmap);
    setOffset(-sourcePixmap.width() / 2.0,
              -sourcePixmap.height() / 2.0);
}

void BaseMageTower::applyShooterFrame(const QPixmap &sourcePixmap)
{
    if (!m_shooter || sourcePixmap.isNull()) {
        return;
    }

    m_shooter->setPixmap(sourcePixmap);
    m_shooter->setOffset(-sourcePixmap.width() / 2.0,
                         -sourcePixmap.height() / 2.0);
}

void BaseMageTower::stopTowerAnimation()
{
    if (!m_towerAnimationTimer) {
        return;
    }

    m_towerAnimationTimer->stop();
    m_towerAnimationTimer->deleteLater();
    m_towerAnimationTimer = nullptr;
}

void BaseMageTower::stopShooterAnimation()
{
    if (!m_shooterAnimationTimer) {
        return;
    }

    m_shooterAnimationTimer->stop();
    m_shooterAnimationTimer->deleteLater();
    m_shooterAnimationTimer = nullptr;
}

void BaseMageTower::resetTowerToIdle()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    const QString frameName = towerIdleFrameName();

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            applyTowerFrame(pixmap);
            return;
        }
    }
}

void BaseMageTower::resetShooterToIdle()
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();
    const QString frameName = shooterIdleFrameName();

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            applyShooterFrame(pixmap);
            return;
        }
    }

    applyShooterFrame(createShooterPixmap());
}
