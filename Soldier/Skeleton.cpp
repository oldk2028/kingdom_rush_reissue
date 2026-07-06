#include "Soldier/Skeleton.h"

#include "Data/AnimationManager.h"
#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QRectF>
#include <QTimer>

Skeleton::Skeleton(const QPointF &scenePoint, QGraphicsItem *parent)
    : BaseSoldier(parent),
      m_birthLocation(parent ? parent->mapFromScene(scenePoint) : scenePoint),
      m_birthTimer(nullptr),
      m_birthFrameIndex(0)
{
    setSoldierStats(1, 5, 50);

    SpriteFrameCache *cache = SpriteFrameCache::instance();
    QPixmap pixmap;
    if (cache->contains(QStringLiteral("skeleton_0001.png"))) {
        pixmap = cache->frame(QStringLiteral("skeleton_0001.png"));
    }

    if (pixmap.isNull()) {
        pixmap = QPixmap(26, 34);
        pixmap.fill(Qt::transparent);

        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(QBrush(QColor(210, 210, 190)));
        painter.setPen(QPen(QColor(80, 80, 70), 2));
        painter.drawEllipse(QRectF(7, 3, 12, 12));
        painter.drawRoundedRect(QRectF(8, 15, 10, 13), 3, 3);
        painter.drawLine(QPointF(8, 28), QPointF(5, 34));
        painter.drawLine(QPointF(18, 28), QPointF(21, 34));
    }

    setupSoldierVisual(pixmap);
    setPos(m_birthLocation);
}

Skeleton::~Skeleton()
{
    if (m_birthTimer) {
        m_birthTimer->stop();
    }
}

void Skeleton::startBirth()
{
    playBirthAnimation();
}

void Skeleton::setPaused(bool paused)
{
    const bool birthTimerActive = m_birthTimer && m_birthTimer->isActive();

    BaseSoldier::setPaused(paused);

    if (!m_birthTimer) {
        return;
    }

    if (paused) {
        m_birthTimer->stop();
    } else if (birthTimerActive || m_birthFrameIndex > 0) {
        m_birthTimer->start();
    }
}

QString Skeleton::idleFrameName() const
{
    return QStringLiteral("skeleton_0001.png");
}

QString Skeleton::runAnimationName() const
{
    return QStringLiteral("skeleton_run");
}

QString Skeleton::attackAnimationName() const
{
    return QStringLiteral("skeleton_attack");
}

QString Skeleton::deathAnimationName() const
{
    return QStringLiteral("skeleton_death");
}

bool Skeleton::removeAfterDeath() const
{
    return true;
}

int Skeleton::attackIntervalMs() const
{
    return 1000;
}

void Skeleton::playBirthAnimation()
{
    const AnimationClip *clip = AnimationManager::instance()->animation(
        QStringLiteral("skeleton_birth"));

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

void Skeleton::finishBirth()
{
    runToLocation(m_birthLocation);
}

void Skeleton::applyBirthFrame(const QPixmap &pixmap)
{
    if (pixmap.isNull()) {
        return;
    }

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
}
