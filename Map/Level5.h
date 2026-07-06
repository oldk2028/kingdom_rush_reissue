#ifndef LEVEL5_H
#define LEVEL5_H

#include "Map/BaseMap.h"

#include <QPointer>

class EffectAnimationItem;

class Level5 : public BaseMap
{
    Q_OBJECT

public:
    explicit Level5(QGraphicsScene *scene, QObject *parent = nullptr);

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
    int initialSpawnDelayForWave(int waveIndex) const override;

private:
    void playDoorBreak();

private:
    QPointer<EffectAnimationItem> m_door;
    bool m_doorBreakStarted = false;
};

#endif
