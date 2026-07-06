#ifndef LEVEL4_H
#define LEVEL4_H

#include "Map/BaseMap.h"

#include <QPointer>

class EffectAnimationItem;

class Level4 : public BaseMap
{
    Q_OBJECT

public:
    explicit Level4(QGraphicsScene *scene, QObject *parent = nullptr);

protected:
    int levelId() const override;
    int startGold() const override;
    int startLife() const override;

    QVector<QPointF> createMainPath() const override;
    QVector<QVector<QVector<QPointF>>> createAllPaths() const override;
    QVector<QPointF> createWaveFlagLocations() const override;
    void addOrnaments() override;
    void addTerrains() override;
    void onWaveStarted(int waveIndex) override;

private:
    void openShipDoor();

private:
    QPointer<EffectAnimationItem> m_shipDoor;
    bool m_shipDoorOpened = false;
};

#endif
