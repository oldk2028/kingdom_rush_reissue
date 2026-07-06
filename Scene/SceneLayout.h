#ifndef SCENE_LAYOUT_H
#define SCENE_LAYOUT_H

#include <QPointF>
#include <QRectF>
#include <QVector>
#include <QtGlobal>

namespace KR
{
struct WorldFlagLayout
{
    int level = 0;
    QPointF nativePoint;
};

QVector<WorldFlagLayout> campaignFlagLayouts();
bool isCampaignLevelImplemented(int level);
QRectF levelSelectPanelRect();
qreal levelSelectPanelScale(const QRectF &panelRect);
QPointF levelSelectReferencePoint(const QRectF &panelRect, qreal x, qreal yFromBottom);
QRectF levelSelectReferenceRect(const QRectF &panelRect,
                                qreal width,
                                qreal height,
                                qreal centerX,
                                qreal centerYFromBottom);
}

#endif
