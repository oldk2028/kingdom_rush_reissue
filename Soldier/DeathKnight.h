#ifndef DEATH_KNIGHT_H
#define DEATH_KNIGHT_H

#include "Soldier/BaseSoldier.h"

#include <QPointF>
#include <QPointer>

class QGraphicsPixmapItem;
class QTimer;

class DeathKnight : public BaseSoldier
{
public:
    explicit DeathKnight(const QPointF &localPoint, QGraphicsItem *parent = nullptr);
    ~DeathKnight() override;

    void startBirth();
    void setRallyPoint(const QPointF &scenePoint);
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
    void setupAura();
    void advanceAuraFrame();

private:
    QPointF m_homePoint;
    QPointer<QTimer> m_birthTimer;
    int m_birthFrameIndex;
    QGraphicsPixmapItem *m_auraItem;
    QVector<QPixmap> m_auraFrames;
    QPointer<QTimer> m_auraTimer;
    int m_auraFrameIndex;
};

#endif
