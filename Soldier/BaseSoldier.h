#ifndef BASE_SOLDIER_H
#define BASE_SOLDIER_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QPointer>
#include <QPointF>
#include <QPixmap>
#include <QTimer>
#include <QString>

class BaseMonster;

class BaseSoldier : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    enum class SoldierState
    {
        None,
        Run,
        Hit,
        Death,
        Wait
    };

public:
    explicit BaseSoldier(QGraphicsItem *parent = nullptr);
    ~BaseSoldier() override;

    void runToLocation(const QPointF &localPoint);
    void removeSoldier();

    bool isDead() const;
    bool isWaiting() const;
    int level() const;
    int force() const;
    int maxHp() const;
    int currentHp() const;
    QPointF homeLocation() const;

    void healToFull();
    void releaseBlockedMonster();
    virtual void setPaused(bool paused);
    bool isPaused() const;

protected:
    struct AttackProfile
    {
        int damage = 0;
        bool takeCounterDamage = true;
        bool healToFull = false;
        bool directDamage = false;
        int goldReward = 0;
        QString animationName;
    };

    void setSoldierStats(int level, int force, int maxHp);
    void setupSoldierVisual(const QPixmap &pixmap);

    virtual QString idleFrameName() const;
    virtual QString runAnimationName() const;
    virtual QString attackAnimationName() const;
    virtual QString deathAnimationName() const;
    virtual bool removeAfterDeath() const;
    virtual int attackIntervalMs() const;
    virtual AttackProfile nextAttackProfile();

    virtual void attackMonster();



    void stopSoldierActivity();

private slots:
    void advanceToDestination();
    void lookingForMonsters();
    void attackTick();

private:
    void beginFightSound();
    void endFightSound();

private:
    void createHealthBar();
    void updateHealthBar();

    void setState(SoldierState state);
    void moveToLocalDestination(const QPointF &destination,
                                bool attackWhenArrived);
    void runToMonster();
    void returnHome();
    void die();

    void checkDirection(const QPointF &localPoint);
    bool monsterIsOnLeft() const;
    QPointF localPointFromScene(const QPointF &scenePoint) const;

    void playAnimation(const QString &animationName, bool loop);
    void resetToIdleFrame();
    void stopAnimation();
    void applyFrame(const QPixmap &pixmap);
    QPixmap createFallbackSoldierPixmap() const;

private:
    int m_level;
    int m_force;
    int m_maxHp;
    int m_currentHp;

    SoldierState m_state;
    SoldierState m_lastAnimatedState;

    QPointF m_homeLocation;
    QPointF m_destination;
    qreal m_speed;
    bool m_attackWhenArrived;
    bool m_paused;
    bool m_moveTimerWasActiveBeforePause;
    bool m_lookTimerWasActiveBeforePause;
    bool m_attackTimerWasActiveBeforePause;
    bool m_animationTimerWasActiveBeforePause;
    bool m_isCountingFightSound;

    QPointer<BaseMonster> m_nearestMonster;

    QTimer m_moveTimer;
    QTimer m_lookForMonsterTimer;
    QTimer m_attackTimer;
    QPointer<QTimer> m_animationTimer;

    QGraphicsRectItem *m_healthBarBg;
    QGraphicsRectItem *m_healthBarFill;
};

#endif
