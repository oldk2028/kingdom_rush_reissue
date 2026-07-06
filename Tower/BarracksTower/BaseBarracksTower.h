#ifndef BASE_BARRACKS_TOWER_H
#define BASE_BARRACKS_TOWER_H

#include "Tower/BaseTower.h"

#include <QPixmap>
#include <QPointer>
#include <QTimer>
#include <QVector>

class BarrackSoldier;
class QGraphicsPixmapItem;

class BaseBarracksTower : public BaseTower
{
    Q_OBJECT

public:
    explicit BaseBarracksTower(QGraphicsItem *parent = nullptr);
    ~BaseBarracksTower() override;

    void activateImmediately() override;
    void removeTower() override;
    void setPaused(bool paused) override;
    void setRallyPoint(const QPointF &scenePoint);
    void setRallyPointScenePositions(const QVector<QPointF> &scenePositions, bool playMoveSound = true);
    QVector<QPointF> rallyPointScenePositions() const;

protected:
    void setupBarracksTowerVisual();
    void attackMonster(BaseMonster *monster) override;

    virtual QVector<QPointF> soldierLocalLocations() const;

private slots:
    void cureSoldiers();

private:
    void createLayerItems();
    void resetLayersToIdle();
    void initSoldiers();
    void cleanupSoldiers();
    void respawnSoldier(int index, const QPointF &homeLocation);

    QString layerFrameName(int layer, int frame = 1) const;
    QString openDoorAnimationName() const;

    QPixmap createLayerPixmap(int layer, int frame = 1) const;
    QPixmap createBarracksTerrainPixmap() const;
    QPixmap createFallbackLayerPixmap(int layer) const;
    QPixmap createFallbackBarracksTerrainPixmap() const;
    QPixmap createTransparentTowerPixmap() const;

    void applyLayerFrame(QGraphicsPixmapItem *layerItem,
                         const QPixmap &sourcePixmap);

    void playDoorOpenAnimation();
    void stopDoorAnimation();

private:
    QGraphicsPixmapItem *m_barracksTerrain;
    QGraphicsPixmapItem *m_towerBase;
    QGraphicsPixmapItem *m_door;

    QVector<QPointer<BarrackSoldier>> m_soldiers;
    QVector<QPointF> m_soldierHomeLocations;

    bool m_soldiersInitialized;
    bool m_cureTimerWasActiveBeforePause;
    QTimer m_cureTimer;
    QPointer<QTimer> m_doorAnimationTimer;
};

#endif
