#ifndef TEMPLAR_TOWER_H
#define TEMPLAR_TOWER_H

#include "Tower/BarracksTower/BaseBarracksTower.h"

#include <QPointer>

class QGraphicsPixmapItem;
class QTimer;

class TemplarTower : public BaseBarracksTower
{
public:
    explicit TemplarTower(QGraphicsItem *parent = nullptr);
    ~TemplarTower() override;

    void activateImmediately() override;
    void removeTower() override;
    void setPaused(bool paused) override;

private:
    void startFireAnimations();
    void stopFireAnimations();

private:
    QGraphicsPixmapItem *m_fireLeft;
    QGraphicsPixmapItem *m_fireRight;
    QPointer<QTimer> m_fireLeftTimer;
    QPointer<QTimer> m_fireRightTimer;
};

#endif
