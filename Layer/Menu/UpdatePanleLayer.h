#ifndef UPDATE_PANLE_LAYER_H
#define UPDATE_PANLE_LAYER_H

#include <QObject>
#include <QGraphicsPixmapItem>

class BaseTower;
class BaseBuildIcon;
class SellIcon;
class UpdateIcon;

class UpdatePanleLayer : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit UpdatePanleLayer(BaseTower *tower,
                              bool canUpgrade,
                              int advancedIcon1 = 0,
                              int advancedIcon2 = 0,
                              QGraphicsItem *parent = nullptr);

    BaseTower *tower() const;
    void clearSelection();
    void refreshByGold(int gold);

signals:
    void sellRequested(BaseTower *tower);
    void upgradeRequested(BaseTower *tower);
    void advancedUpgradeRequested(BaseTower *tower, int branch);
    void rallyRequested(BaseTower *tower);

private slots:
    void onIconClicked(BaseBuildIcon *icon);

private:
    QPixmap createPanelPixmap() const;
    QPixmap createRangePixmap() const;
    QPixmap createLockPixmap() const;

    void addIcons();
    void showTowerRange();
    void showNextTowerRange();
    void hideNextTowerRange();
    bool isBarracksTower() const;

private:
    BaseTower *m_tower;
    UpdateIcon *m_updateIcon;
    BaseBuildIcon *m_advancedIcon1;
    BaseBuildIcon *m_advancedIcon2;
    SellIcon *m_sellIcon;
    BaseBuildIcon *m_rallyIcon;
    BaseBuildIcon *m_selectedIcon;

    QGraphicsPixmapItem *m_lockIcon;
    QGraphicsPixmapItem *m_rangeCircle;
    QGraphicsPixmapItem *m_nextRangeCircle;

    bool m_canUpgrade;
    int m_advancedIconType1;
    int m_advancedIconType2;
};

#endif
