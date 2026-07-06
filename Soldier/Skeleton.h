#ifndef SKELETON_H
#define SKELETON_H

#include "Soldier/BaseSoldier.h"

#include <QPointF>
#include <QPointer>

class QTimer;

class Skeleton : public BaseSoldier
{
public:
    explicit Skeleton(const QPointF &scenePoint, QGraphicsItem *parent = nullptr);
    ~Skeleton() override;

    void startBirth();
    void setPaused(bool paused) override;

protected:
    QString idleFrameName() const override;
    QString runAnimationName() const override;
    QString attackAnimationName() const override;
    QString deathAnimationName() const override;
    bool removeAfterDeath() const override;
    int attackIntervalMs() const override;

private:
    void playBirthAnimation();
    void finishBirth();
    void applyBirthFrame(const QPixmap &pixmap);

private:
    QPointF m_birthLocation;
    QPointer<QTimer> m_birthTimer;
    int m_birthFrameIndex;
};

#endif
