#ifndef TOWER_PANLE_LAYER_H
#define TOWER_PANLE_LAYER_H

#include <QObject>
#include <QGraphicsPixmapItem>

class Terrain;
class BaseBuildIcon;

class TowerPanleLayer : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit TowerPanleLayer(Terrain *terrain, QGraphicsItem *parent = nullptr);

    Terrain *terrain() const;

    void refreshByGold(int gold);
    void clearSelection();

signals:
    void buildRequested(Terrain *terrain, int type, int money);
    void previewRequested(Terrain *terrain, int type);

private slots:
    void onIconClicked(BaseBuildIcon *icon);
    void onIconHovered(BaseBuildIcon *icon);

private:
    void addIcons();
    void setSelectedIcon(BaseBuildIcon *icon);
    void showPreview(int type);

    QPixmap createPanelPixmap() const;
    QPixmap createRangePixmap() const;
    QPixmap createPreviewPixmap(int type) const;

    QString previewFrameName(int type) const;
    qreal previewScopeForType(int type) const;
    qreal previewYOffsetForType(int type) const;

private:
    Terrain *m_terrain;

    BaseBuildIcon *m_archerIcon;
    BaseBuildIcon *m_barracksIcon;
    BaseBuildIcon *m_mageIcon;
    BaseBuildIcon *m_artilleryIcon;

    BaseBuildIcon *m_selectedIcon;

    QGraphicsPixmapItem *m_rangeCircle;
    QGraphicsPixmapItem *m_tempTower;
};

#endif
