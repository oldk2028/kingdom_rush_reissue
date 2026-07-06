#include "Tower/ArrowTower/BaseArrowTower.h"

#include "Bullet/Arrow.h"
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
#include <QTimer>
#include <QTransform>

BaseArrowTower::BaseArrowTower(QGraphicsItem *parent)
    : BaseTower(parent),
    m_leftShooter(nullptr),
    m_rightShooter(nullptr),
    m_nextShotFromLeft(true),
    m_leftShooterAnimationTimer(nullptr),
    m_rightShooterAnimationTimer(nullptr)
{
}

BaseArrowTower::~BaseArrowTower()
{
    stopShooterAnimation(true);
    stopShooterAnimation(false);
}

void BaseArrowTower::setupArrowTowerVisual(const QPixmap &towerPixmap)
{
    setPixmap(towerPixmap);
    setOffset(-towerPixmap.width() / 2.0,
              -towerPixmap.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);

    updateShooterVisuals();
}

void BaseArrowTower::updateShooterVisuals()
{
    const QPixmap shooterPixmap = createShooterPixmap();

    if (!m_leftShooter) {
        m_leftShooter = new QGraphicsPixmapItem(this);
    }

    if (!m_rightShooter) {
        m_rightShooter = new QGraphicsPixmapItem(this);
    }

    m_leftShooter->setPixmap(shooterPixmap);
    m_rightShooter->setPixmap(shooterPixmap);

    m_leftShooter->setOffset(-shooterPixmap.width() / 2.0,
                             -shooterPixmap.height() / 2.0);
    m_rightShooter->setOffset(-shooterPixmap.width() / 2.0,
                              -shooterPixmap.height() / 2.0);

    m_leftShooter->setTransformationMode(Qt::SmoothTransformation);
    m_rightShooter->setTransformationMode(Qt::SmoothTransformation);

    m_leftShooter->setPos(leftShooterLocalPos());
    m_rightShooter->setPos(rightShooterLocalPos());

    m_leftShooter->setZValue(2);
    m_rightShooter->setZValue(2);
}

void BaseArrowTower::attackMonster(BaseMonster *monster)
{
    if (!monster || !scene()) {
        return;
    }

    const bool useLeftShooter = m_nextShotFromLeft;
    m_nextShotFromLeft = !m_nextShotFromLeft;

    const QPointF bulletLocalPos = useLeftShooter
                                       ? leftBulletStartLocalPos()
                                       : rightBulletStartLocalPos();

    const QPointF bulletScenePos = mapToScene(bulletLocalPos);
    const QPointF targetScenePos = monster->centerPos();

    Arrow *arrow = new Arrow();
    arrow->setMaxForce(force());
    arrow->setTarget(monster);
    arrow->setZValue(80);

    constexpr qreal kArrowArcHeight = 200.0;
    constexpr int kArrowFlightDurationMs = 500;

    const QPointF controlPoint1(bulletScenePos.x(),
                                bulletScenePos.y() - kArrowArcHeight);
    const QPointF controlPoint2(targetScenePos.x(),
                                targetScenePos.y() - kArrowArcHeight);

    arrow->setBezierPath(bulletScenePos,
                         controlPoint1,
                         controlPoint2,
                         targetScenePos,
                         kArrowFlightDurationMs);

    scene()->addItem(arrow);

    if (useLeftShooter) {
        SoundManager::playArrowShoot1();
    } else {
        SoundManager::playArrowShoot2();
    }

    onShooterAttack(useLeftShooter, monster);

    arrow->shoot();
}

QPointF BaseArrowTower::leftShooterLocalPos() const
{
    return QPointF(-10.0, -18.0);
}

QPointF BaseArrowTower::rightShooterLocalPos() const
{
    return QPointF(10.0, -18.0);
}

QPointF BaseArrowTower::leftBulletStartLocalPos() const
{
    return QPointF(-10.0, -30.0);
}

QPointF BaseArrowTower::rightBulletStartLocalPos() const
{
    return QPointF(10.0, -30.0);
}

QPixmap BaseArrowTower::createShooterPixmap() const
{
    const QString frameName =
        QString("tower_archer_lvl%1_shooter_0001.png").arg(level());

    SpriteFrameCache *cache = SpriteFrameCache::instance();

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            return pixmap;
        }
    }

    QPixmap pixmap(16, 22);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor(45, 30, 20), 2));
    painter.setBrush(QBrush(QColor(132, 88, 45)));
    painter.drawEllipse(QRectF(4, 1, 8, 8));

    painter.setBrush(QBrush(QColor(70, 110, 60)));
    painter.drawRoundedRect(QRectF(3, 9, 10, 11), 3, 3);

    painter.setPen(QPen(QColor(60, 38, 20), 2));
    painter.drawLine(QPointF(2, 12), QPointF(14, 12));

    return pixmap;
}

void BaseArrowTower::onShooterAttack(bool leftShooter, BaseMonster *monster)
{
    if (!monster) {
        return;
    }

    QGraphicsPixmapItem *shooter = leftShooter
                                       ? m_leftShooter
                                       : m_rightShooter;

    if (!shooter) {
        return;
    }

    const QPointF bulletLocalPos = leftShooter
                                       ? leftBulletStartLocalPos()
                                       : rightBulletStartLocalPos();

    const QPointF bulletScenePos = mapToScene(bulletLocalPos);
    const QPointF targetScenePos = monster->centerPos();

    const bool targetOnLeft = targetScenePos.x() < bulletScenePos.x();
    const bool targetAbove = targetScenePos.y() < bulletScenePos.y();

    playShooterAnimation(shooter,
                         leftShooter,
                         shootAnimationName(targetAbove),
                         targetOnLeft,
                         targetAbove);
}

QString BaseArrowTower::shootAnimationName(bool targetAbove) const
{
    return QString("level%1_shoot_%2")
    .arg(level())
        .arg(targetAbove ? "top" : "down");
}

QString BaseArrowTower::idleShooterFrameName(bool targetAbove) const
{

    if (targetAbove) {
        return "tower_archer_lvl3_shooter_0002.png";
    }

    return QString("tower_archer_lvl%1_shooter_0001.png").arg(level());
}

void BaseArrowTower::playShooterAnimation(QGraphicsPixmapItem *shooter,
                                          bool leftShooter,
                                          const QString &animationName,
                                          bool targetOnLeft,
                                          bool targetAbove)
{
    if (!shooter) {
        return;
    }

    stopShooterAnimation(leftShooter);

    const AnimationClip *clip =
        AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        resetShooterToIdle(shooter, targetOnLeft, targetAbove);
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);

    QPointer<QTimer> &timerPointer = leftShooter
                                         ? m_leftShooterAnimationTimer
                                         : m_rightShooterAnimationTimer;

    timerPointer = timer;

    int *frameIndex = new int(0);

    applyShooterFrame(shooter,
                      frames.at(*frameIndex),
                      targetOnLeft);

    connect(timer, &QTimer::timeout,
            this,
            [this,
             shooter,
             frames,
             targetOnLeft,
             targetAbove,
             leftShooter,
             frameIndex,
             timer]() mutable {
                ++(*frameIndex);

                if (*frameIndex >= frames.size()) {
                    resetShooterToIdle(shooter, targetOnLeft, targetAbove);

                    QPointer<QTimer> &timerPointer = leftShooter
                                                         ? m_leftShooterAnimationTimer
                                                         : m_rightShooterAnimationTimer;

                    if (timerPointer == timer) {
                        timerPointer = nullptr;
                    }

                    timer->stop();
                    timer->deleteLater();
                    delete frameIndex;
                    return;
                }

                applyShooterFrame(shooter,
                                  frames.at(*frameIndex),
                                  targetOnLeft);
            });

    timer->start();
}

void BaseArrowTower::applyShooterFrame(QGraphicsPixmapItem *shooter,
                                       const QPixmap &sourcePixmap,
                                       bool flipped)
{
    if (!shooter || sourcePixmap.isNull()) {
        return;
    }

    QPixmap pixmap = sourcePixmap;

    if (flipped) {
        QTransform transform;
        transform.scale(-1.0, 1.0);
        pixmap = pixmap.transformed(transform, Qt::SmoothTransformation);
    }

    shooter->setPixmap(pixmap);
    shooter->setOffset(-pixmap.width() / 2.0,
                       -pixmap.height() / 2.0);
}

void BaseArrowTower::stopShooterAnimation(bool leftShooter)
{
    QPointer<QTimer> &timerPointer = leftShooter
                                         ? m_leftShooterAnimationTimer
                                         : m_rightShooterAnimationTimer;

    if (!timerPointer) {
        return;
    }

    timerPointer->stop();
    timerPointer->deleteLater();
    timerPointer = nullptr;
}

void BaseArrowTower::resetShooterToIdle(QGraphicsPixmapItem *shooter,
                                        bool targetOnLeft,
                                        bool targetAbove)
{
    if (!shooter) {
        return;
    }

    SpriteFrameCache *cache = SpriteFrameCache::instance();

    const QString frameName = idleShooterFrameName(targetAbove);

    if (cache->contains(frameName)) {
        const QPixmap pixmap = cache->frame(frameName);

        if (!pixmap.isNull()) {
            applyShooterFrame(shooter, pixmap, targetOnLeft);
            return;
        }
    }

    applyShooterFrame(shooter, createShooterPixmap(), targetOnLeft);
}
