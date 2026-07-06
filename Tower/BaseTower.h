#ifndef BASE_TOWER_H
#define BASE_TOWER_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QPointF>
#include <QPointer>
#include <QString>
#include <QTimer>

class BaseMonster;
class BuildProgressItem;
class Terrain;

enum class TowerType
{
    ArcherLevel1,
    ArcherLevel2,
    ArcherLevel3,
    CrossbowHunter,
    TotemTower,

    MageLevel1,
    MageLevel2,
    MageLevel3,
    NecromancerTower,
    ArchMageTower,

    ArtilleryLevel1,
    ArtilleryLevel2,
    ArtilleryLevel3,
    EarthquakeTower,
    MechsTower,

    BarracksLevel1,
    BarracksLevel2,
    BarracksLevel3,
    AssassinTower,
    TemplarTower
};

class BaseTower : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit BaseTower(QGraphicsItem *parent = nullptr);
    ~BaseTower() override;

    Terrain *terrain() const;
    void setTerrain(Terrain *terrain);

    TowerType towerType() const;
    int level() const;
    int force() const;
    qreal scope() const;
    int buildMoney() const;
    int updateMoney() const;
    qreal attackIntervalMs() const;
    bool isPaused() const;
    bool isBuilt() const;
    bool isBuilding() const;

    virtual void buildTower();
    virtual void activateImmediately();
    virtual void upgradeTower();
    virtual void sellTower();
    virtual void removeTower();
    virtual void setPaused(bool paused);

signals:
    void clicked(BaseTower *tower);
    void sold(BaseTower *tower);
    void buildFinished(BaseTower *tower);

protected:
    void setTowerStats(TowerType towerType,
                       int level,
                       int force,
                       qreal scope,
                       int buildMoney,
                       int updateMoney,
                       qreal attackIntervalMs);

    BaseMonster *findNearestMonster() const;

    virtual bool canAttackMonster(BaseMonster *monster) const;
    virtual void attackMonster(BaseMonster *monster) = 0;

    virtual QString constructingFrameName() const;

    void startAttackTimer();
    void stopAttackTimer();

    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

protected slots:
    void tryAttack();
    void finishBuilding();

private:
    void showBuildProgressItem();
    void closeBuildProgressItem();

    void playEffect(const QString &animationName,
                    const QPointF &sceneOffset,
                    qreal effectZValue) const;
    void playReadySound() const;

protected:
    TowerType m_towerType;
    int m_level;
    int m_force;
    qreal m_scope;
    int m_buildMoney;
    int m_updateMoney;
    qreal m_attackIntervalMs;
    bool m_isBuilt;
    Terrain *m_terrain;
    bool m_isBuilding;
    bool m_paused;

private:
    QTimer m_attackTimer;
    QTimer m_buildTimer;
    bool m_attackTimerWasActiveBeforePause;
    bool m_buildTimerWasActiveBeforePause;
    QPointer<BuildProgressItem> m_buildProgressItem;
};

#endif
