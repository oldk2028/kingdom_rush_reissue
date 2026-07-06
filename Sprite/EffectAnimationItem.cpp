#include "Sprite/EffectAnimationItem.h"

#include "Data/AnimationManager.h"

#include <QDebug>
#include <QGraphicsScene>

EffectAnimationItem::EffectAnimationItem(const QString &animationName,
                                         QGraphicsItem *parent)
    : QObject(),
    QGraphicsPixmapItem(parent),
    m_intervalMs(40),
    m_currentIndex(0),
    m_loop(false),
    m_deleteWhenFinished(true),
    m_holdLastFrame(false),
    m_paused(false),
    m_timerWasActiveBeforePause(false)
{
    const AnimationClip *clip = AnimationManager::instance()->animation(animationName);

    if (!clip || !clip->isValid()) {
        qWarning() << "EffectAnimationItem: invalid animation:" << animationName;
        return;
    }

    m_frames = clip->frames;
    m_intervalMs = clip->intervalMs;

    setTransformationMode(Qt::SmoothTransformation);
    setZValue(900);

    applyFrame(0);

    connect(&m_timer, &QTimer::timeout,
            this, &EffectAnimationItem::showNextFrame);
}

bool EffectAnimationItem::isValid() const
{
    return !m_frames.isEmpty() && m_intervalMs > 0;
}

void EffectAnimationItem::start(bool deleteWhenFinished)
{
    if (!isValid()) {
        if (deleteWhenFinished) {
            finish();
        }
        return;
    }

    m_deleteWhenFinished = deleteWhenFinished;
    m_currentIndex = 0;

    applyFrame(m_currentIndex);
    show();

    if (!m_paused) {
        m_timer.start(m_intervalMs);
    }
}

void EffectAnimationItem::stop()
{
    m_timer.stop();
}

void EffectAnimationItem::setLoop(bool loop)
{
    m_loop = loop;
}

void EffectAnimationItem::setPaused(bool paused)
{
    if (m_paused == paused) {
        return;
    }

    m_paused = paused;

    if (m_paused) {
        m_timerWasActiveBeforePause = m_timer.isActive();
        m_timer.stop();
        return;
    }

    if (m_timerWasActiveBeforePause && isValid()) {
        m_timer.start(m_intervalMs);
    }
}

bool EffectAnimationItem::isPaused() const
{
    return m_paused;
}

void EffectAnimationItem::setHoldLastFrame(bool holdLastFrame)
{
    m_holdLastFrame = holdLastFrame;
}

void EffectAnimationItem::showNextFrame()
{
    if (m_paused) {
        return;
    }

    if (!isValid()) {
        finish();
        return;
    }

    ++m_currentIndex;

    if (m_currentIndex >= m_frames.size()) {
        if (m_loop) {
            m_currentIndex = 0;
        } else {
            finish();
            return;
        }
    }

    applyFrame(m_currentIndex);
}

void EffectAnimationItem::finish()
{
    m_timer.stop();

    if (!m_deleteWhenFinished && m_holdLastFrame && isValid()) {
        m_currentIndex = m_frames.size() - 1;
        applyFrame(m_currentIndex);
        show();
        return;
    }

    hide();

    if (m_deleteWhenFinished) {
        if (scene()) {
            scene()->removeItem(this);
        }

        deleteLater();
    }
}

void EffectAnimationItem::applyFrame(int index)
{
    if (index < 0 || index >= m_frames.size()) {
        return;
    }

    const QPixmap pixmap = m_frames[index];

    setPixmap(pixmap);
    setOffset(-pixmap.width() / 2.0,
              -pixmap.height() / 2.0);
}
