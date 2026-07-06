#ifndef LEVEL_DATA_LOADER_H
#define LEVEL_DATA_LOADER_H

#include <QPointF>
#include <QVector>

namespace LevelDataLoader
{
QVector<QVector<QVector<QPointF>>> loadPaths(int levelId);
QVector<QPointF> loadPath(int levelId, int roadIndex, int pathIndex);
}

#endif
