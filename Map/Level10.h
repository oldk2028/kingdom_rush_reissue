#ifndef LEVEL10_H
#define LEVEL10_H

#include "Map/BaseMap.h"

#include <QPointer>

class EffectAnimationItem;

class Level10 : public BaseMap
{
    Q_OBJECT

public:
    explicit Level10(QGraphicsScene *scene, QObject *parent = nullptr);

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
    void playTempleTowerRise();
    bool waveDataContainsBoss() const;

private:
    QPointer<EffectAnimationItem> m_templeTower;
    bool m_templeTowerPlayed = false;
    bool m_bossSpawnedFromHook = false;
};

#endif
