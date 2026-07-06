#ifndef SCENE_DEFS_H
#define SCENE_DEFS_H

#include <QRectF>

inline constexpr qreal kSceneWidth = 1200.0;
inline constexpr qreal kSceneHeight = 1001.0;
inline constexpr qreal kMapNativeWidth = 1280.0;
inline constexpr qreal kMapNativeHeight = 1020.0;
inline constexpr qreal kLevelSelectNativeWidth = 1136.0;
inline constexpr qreal kLevelSelectNativeHeight = 640.0;

inline QRectF centeredRect(qreal width, qreal height, qreal centerX, qreal centerY)
{
    return QRectF(centerX - width / 2.0,
                  centerY - height / 2.0,
                  width,
                  height);
}

#endif
