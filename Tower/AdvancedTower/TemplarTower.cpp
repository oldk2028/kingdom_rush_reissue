#include "Tower/AdvancedTower/TemplarTower.h"

#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"

#include <QColor>
#include <QGraphicsPixmapItem>
#include <QPointF>
#include <QSize>

using namespace AdvancedTowerVisuals;

TemplarTower::TemplarTower(QGraphicsItem *parent)
    : BaseBarracksTower(parent),
      m_fireLeft(nullptr),
      m_fireRight(nullptr),
      m_fireLeftTimer(nullptr),
      m_fireRightTimer(nullptr)
{
    setTowerStats(TowerType::TemplarTower,
                  5,
                  20,
                  175.0,
                  570,
                  0,
                  0.0);

    setupBarracksTowerVisual();


    m_fireRight = createLayer(this,
                              "TemplarTower_Fire_0001.png",
                              QSize(34, 44),
                              QColor(230, 120, 45),
                              "F",
                              3,
                              QPointF(20.0, -20.0));

    m_fireLeft = createLayer(this,
                             "TemplarTower_Fire_0001.png",
                             QSize(34, 44),
                             QColor(230, 120, 45),
                             "F",
                             3,
                             QPointF(-20.0, -20.0));

    m_fireLeft->setVisible(false);
    m_fireRight->setVisible(false);
}

TemplarTower::~TemplarTower()
{
    stopFireAnimations();
}

void TemplarTower::activateImmediately()
{
    BaseBarracksTower::activateImmediately();
    startFireAnimations();
}

void TemplarTower::removeTower()
{
    stopFireAnimations();
    BaseBarracksTower::removeTower();
}

void TemplarTower::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        stopFireAnimations();
        BaseBarracksTower::setPaused(true);
        return;
    }

    BaseBarracksTower::setPaused(false);

    if (isBuilt()) {
        startFireAnimations();
    }
}

void TemplarTower::startFireAnimations()
{
    if (!m_fireLeft || !m_fireRight) {
        return;
    }

    m_fireLeft->setVisible(true);
    m_fireRight->setVisible(true);

    playRepeat(this, m_fireLeft, m_fireLeftTimer, "level5_barracks_fire");
    playRepeat(this, m_fireRight, m_fireRightTimer, "level5_barracks_fire");
}

void TemplarTower::stopFireAnimations()
{
    stopTimer(m_fireLeftTimer);
    stopTimer(m_fireRightTimer);
}
