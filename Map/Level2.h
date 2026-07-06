#ifndef LEVEL2_H
#define LEVEL2_H

#include "Map/BaseMap.h"

class Level2 : public BaseMap
{
    Q_OBJECT

public:
    explicit Level2(QGraphicsScene *scene, QObject *parent = nullptr);

protected:
    int levelId() const override;
    int startGold() const override;
    int startLife() const override;

    QVector<QPointF> createMainPath() const override;
    QVector<QVector<QVector<QPointF>>> createAllPaths() const override;
    QVector<QPointF> createWaveFlagLocations() const override;
    void addOrnaments() override;
    void addTerrains() override;
};

#endif
