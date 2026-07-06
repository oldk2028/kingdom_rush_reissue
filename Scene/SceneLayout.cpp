#include "Scene/SceneLayout.h"

#include "Scene/SceneScreen.h"

namespace KR
{
QVector<WorldFlagLayout> campaignFlagLayouts()
{


    return {
        {0, QPointF(375.0, 775.0)},
        {1, QPointF(495.0, 735.0)},
        {2, QPointF(510.0, 620.0)},
        {3, QPointF(370.0, 575.0)},
        {4, QPointF(205.0, 505.0)},
        {5, QPointF(455.0, 305.0)},
        {6, QPointF(690.0, 420.0)},
        {7, QPointF(855.0, 254.0)},
        {8, QPointF(1020.0, 340.0)},
        {9, QPointF(934.0, 490.0)},
        {10, QPointF(830.0, 560.0)},
        {11, QPointF(795.0, 710.0)},
        {12, QPointF(910.0, 770.0)},
        {13, QPointF(1015.0, 770.0)}
    };
}

bool isCampaignLevelImplemented(int level)
{
    return level >= 0 && level <= 12;
}

QRectF levelSelectPanelRect()
{
    const qreal panelWidth = 1180.0;
    const qreal panelScale = panelWidth / LevelSelectNativeWidth;
    const qreal panelHeight = LevelSelectNativeHeight * panelScale;
    return QRectF((SceneWidth - panelWidth) / 2.0,
                  (SceneHeight - panelHeight) / 2.0,
                  panelWidth,
                  panelHeight);
}

qreal levelSelectPanelScale(const QRectF &panelRect)
{
    return panelRect.width() / LevelSelectNativeWidth;
}

QPointF levelSelectReferencePoint(const QRectF &panelRect, qreal x, qreal yFromBottom)
{
    const qreal scale = levelSelectPanelScale(panelRect);
    return QPointF(panelRect.left() + x * scale,
                   panelRect.top() + (LevelSelectNativeHeight - yFromBottom) * scale);
}

QRectF levelSelectReferenceRect(const QRectF &panelRect,
                                qreal width,
                                qreal height,
                                qreal centerX,
                                qreal centerYFromBottom)
{
    const qreal scale = levelSelectPanelScale(panelRect);
    const QPointF center = levelSelectReferencePoint(panelRect, centerX, centerYFromBottom);
    return centeredRect(width * scale,
                        height * scale,
                        center.x(),
                        center.y());
}
}
