#include "Soldier/DeathKnight.h"

#include "Data/AnimationManager.h"
#include "Data/SoundManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsPixmapItem>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>
#include <QTimer>

DeathKnight::DeathKnight(const QPointF &localPoint, QGraphicsItem *parent)
    : BaseSoldier(parent),
      m_homePoint(localPoint),
      m_birthTimer(nullptr),
      m_birthFrameIndex(0),
      m_auraItem(nullptr),
      m_auraTimer(nullptr),
      m_auraFrameIndex(0)
{
    setSoldierStats(5, 30, 250);

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    QPixmap pixmap;
    if (cache->contains(QStringLiteral("NecromancerDeathKnight_0001.png"))) {
        pixmap = cache->frame(QStringLiteral("NecromancerDeathKnight_0001.png"));
    }

    if (pixmap.isNull()) {
        pixmap = QPixmap(38, 52);
        pixmap.fill(Qt::transparent);

        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(QBrush(QColor(55, 65, 75)));
        painter.setPen(QPen(QColor(25, 25, 30), 2));
        painter.drawRoundedRect(QRectF(10, 18, 18, 24), 5, 5);
        painter.setBrush(QBrush(QColor(190, 205, 210)));
        painter.drawEllipse(QRectF(10, 4, 16, 16));
        painter.setPen(QPen(QColor(80, 210, 140), 3));
        painter.drawLine(QPointF(29, 22), QPointF(36, 8));
    }

    setupSoldierVisual(pixmap);
    setPos(m_homePoint);
    setupAura();
}

DeathKnight::~DeathKnight()
{
    if (m_birthTimer) {
        m_birthTimer->stop();
    }
    if (m_auraTimer) {
        m_auraTimer->stop();
    }
}

void DeathKnight::startBirth()
{
    SoundManager::playDeathKnightReady();
    playBirthAnimation();
}

void DeathKnight::setRallyPoint(const QPointF &scenePoint)
{
    const QPointF localPoint = parentItem()
                                   ? parentItem()->mapFromScene(scenePoint)
                                   : scenePoint;

    m_homePoint = localPoint;
    SoundManager::playDeathKnightTaunt();
    runToLocation(m_homePoint);
}

void DeathKnight::setPaused(bool paused)
{
    const bool birthTimerActive = m_birthTimer && m_birthTimer->isActive();
    const bool auraTimerActive = m_auraTimer && m_auraTimer->isActive();

    BaseSoldier::setPaused(paused);

    if (m_birthTimer) {
        if (paused) {
            m_birthTimer->stop();
        } else if (birthTimerActive || m_birthFrameIndex > 0) {
            m_birthTimer->start();
        }
    }

    if (m_auraTimer) {
        if (paused) {
            m_auraTimer->stop();
        } else if (auraTimerActive) {
            m_auraTimer->start();
        }
    }
}

QString DeathKnight::idleFrameName() const
{
    return QStringLiteral("NecromancerDeathKnight_0001.png");
}

QString DeathKnight::runAnimationName() const
{
    return QStringLiteral("DK_run");
}

QString DeathKnight::attackAnimationName() const
{
    return QStringLiteral("DK_attack");
}

QString DeathKnight::deathAnimationName() const
{
    return QStringLiteral("DK_death");
}

bool DeathKnight::removeAfterDeath() const
{
    return false;
}

int DeathKnight::attackIntervalMs() const
{
    return 1000;
}

void DeathKnight::playBirthAnimation()
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("DK_birth"));

    if (!clip || !clip->isValid()) {
        finishBirth();
        return;
    }

    QVector<QPixmap> frames = clip->frames;
    const int intervalMs = clip->intervalMs;

    if (m_birthTimer) {
        m_birthTimer->stop();
        m_birthTimer->deleteLater();
    }

    m_birthFrameIndex = 0;
    applyBirthFrame(frames.first());

    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    m_birthTimer = timer;

    connect(timer, &QTimer::timeout,
            this,
            [this, frames, timer]() {
                ++m_birthFrameIndex;

                if (m_birthFrameIndex >= frames.size()) {
                    timer->stop();
                    timer->deleteLater();
                    if (m_birthTimer == timer) {
                        m_birthTimer = nullptr;
                    }
                    finishBirth();
                    return;
                }

                applyBirthFrame(frames.at(m_birthFrameIndex));
            });

    if (!isPaused()) {
        timer->start();
    }
}

void DeathKnight::finishBirth()
{
    runToLocation(m_homePoint);
}

void DeathKnight::applyBirthFrame(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
}

void DeathKnight::setupAura()
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("DK_aura"));

    if (!clip || !clip->isValid()) {
        return;
    }

    m_auraFrames = clip->frames;
    m_auraFrameIndex = 0;

    m_auraItem = new QGraphicsPixmapItem(this);
    m_auraItem->setPixmap(m_auraFrames.first());
    m_auraItem->setOffset(-m_auraFrames.first().width() / 2.0,
                          -m_auraFrames.first().height() / 2.0);
    m_auraItem->setPos(0.0, 2.0);
    m_auraItem->setZValue(-1);
    m_auraItem->setOpacity(0.8);
    m_auraItem->setTransformationMode(Qt::SmoothTransformation);

    QTimer *timer = new QTimer(this);
    timer->setInterval(40);
    m_auraTimer = timer;
    connect(timer, &QTimer::timeout,
            this, &DeathKnight::advanceAuraFrame);

    if (!isPaused()) {
        timer->start();
    }
}

void DeathKnight::advanceAuraFrame()
{
    if (isPaused() || m_auraFrames.isEmpty() || !m_auraItem) {
        return;
    }

    m_auraFrameIndex = (m_auraFrameIndex + 1) % m_auraFrames.size();
    const QPixmap frame = m_auraFrames.at(m_auraFrameIndex);
    m_auraItem->setPixmap(frame);
    m_auraItem->setOffset(-frame.width() / 2.0,
                          -frame.height() / 2.0);
}
