#ifndef LEVEL13_H
#define LEVEL13_H

#include "Map/BaseMap.h"

class Level13 : public BaseMap
{
    Q_OBJECT

public:
    explicit Level13(QGraphicsScene *scene, QObject *parent = nullptr);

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
