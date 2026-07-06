#ifndef EFFECT_ANIMATION_ITEM_H
#define EFFECT_ANIMATION_ITEM_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QString>
#include <QTimer>
#include <QVector>

class EffectAnimationItem : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit EffectAnimationItem(const QString &animationName,
                                 QGraphicsItem *parent = nullptr);

    bool isValid() const;

    void start(bool deleteWhenFinished = true);
    void stop();
    void setLoop(bool loop);
    void setPaused(bool paused);
    bool isPaused() const;
    void setHoldLastFrame(bool holdLastFrame);

private slots:
    void showNextFrame();

private:
    void finish();
    void applyFrame(int index);

private:
    QVector<QPixmap> m_frames;
    int m_intervalMs;
    int m_currentIndex;
    bool m_loop;
    bool m_deleteWhenFinished;
    bool m_holdLastFrame;
    bool m_paused;
    bool m_timerWasActiveBeforePause;
    QTimer m_timer;
};

#endif
