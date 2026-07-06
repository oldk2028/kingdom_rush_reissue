#ifndef BASE_MONSTER_H
#define BASE_MONSTER_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QColor>
#include <QSize>
#include <QPixmap>
#include <QString>
#include <QTimer>
#include <QVector>

class QGraphicsRectItem;

enum class MonsterState
{
    None,
    WalkRight,
    WalkLeft,
    WalkUp,
    WalkDown,
    AttackLeft,
    AttackRight,
    Death
};


enum class MonsterType
{
    Thug = 0,
    Raider = 1,
    Wolf = 2,
    Immortal = 3,
    Fallen = 4,
    WaspHornet = 5,
    WaspQueen = 6,
    Scorpion = 7,
    Tremor = 8,
    Munra = 9,
    Executioner = 10,
    Canibal = 11,
    Gorilla = 12,
    Hunter = 13,
    Priest = 14,
    Shaman = 15,
    Shield = 16,
    WingRider = 17,
    Blazefang = 18,
    Broodguard = 19,
    Elite = 20,
    Myrmidon = 21,
    Nightscale = 22,
    Quetzal = 23,
    BossEfreeti = 100,
    Efreeti = 101,
    BossCanibal = 102,
    CanibalOffspring = 103
};



class BaseMonster : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit BaseMonster(const QVector<QPointF> &path, QGraphicsItem *parent = nullptr);
    ~BaseMonster() override;

    void startWalking();
    void startWalkingWithIntro(const QString &animationName);
    void stopWalking();
    void restartWalking();
    void setPaused(bool paused);
    bool isPaused() const;
    void takeDamage(int damage);
    void takeDirectDamage(int damage);
    void heal(int amount);
    void applySlow(int durationMs, qreal speedReduction);
    void applyTemporaryArmorBonus(int bonusArmor, int durationMs);

    bool isDead() const;
    bool isBlockedBySoldier() const;
    bool canBeBlockedBySoldier() const;
    bool canBeTargetedByTower() const;
    void setBlockedBySoldier(bool blocked);
    void startAttackingSoldierAt(const QPointF &soldierScenePos);
    int force() const;
    int rewardGold() const;
    int armor() const;
    int currentHp() const;
    int maxHp() const;
    bool isWounded() const;
    MonsterType monsterType() const;
    QPointF centerPos() const;

signals:
    void reachedGoal(BaseMonster *monster);
    void killed(BaseMonster *monster);
    void spawnRequested(int type, const QVector<QPointF> &path, bool playIntroAnimation);

protected:
    void setMonsterStats(int maxHp, qreal speed, int rewardGold, int force = 8);
    void setMonsterPixmap(const QPixmap &pixmap);
    void setMonsterType(MonsterType type);
    void setArmor(int armor);
    void setCanBeBlockedBySoldier(bool canBeBlocked);
    void setCanBeTargetedByTower(bool canBeTargeted);
    void setHealthBarColor(const QColor &color);
    void setHealthBarVisible(bool visible);
    void setIdleFrameName(const QString &frameName);
    QPixmap monsterPixmapFromFrame(const QString &frameName,
                                   const QSize &fallbackSize,
                                   const QColor &fallbackColor) const;

    QVector<QPointF> remainingPathFromCurrent() const;
    int currentTargetPathIndex() const;
    const QVector<QPointF> &currentPath() const;
    bool prepareContinueFromPathIndex(const QVector<QPointF> &path, int currentIndex);
    bool playTemporaryMonsterAnimation(const QString &animationName,
                                       bool flipHorizontally = false,
                                       bool resumeWalkingWhenFinished = true);

    virtual void onDeathStarted();
    virtual void onStateChanged(MonsterState state);
    virtual void onPauseChanged(bool paused);

private slots:
    void advanceAlongPath();
    void finishSlowEffect();
    void finishArmorBonusEffect();

private:
    void updateHealthBar();
    void die();
    void finishAtGoal();
    void setState(MonsterState state);

    QString animationBaseName() const;
    QString animationNameForState(MonsterState state) const;
    MonsterState walkingStateTowardTarget() const;

    void playMonsterAnimation(const QString &animationName,
                              bool loop,
                              bool flipHorizontally,
                              bool removeWhenFinished = false);
    void stopMonsterAnimation();
    void advanceMonsterAnimationFrame();
    void applyMonsterFrame(const QPixmap &sourcePixmap, bool flipHorizontally);
    void removeFromSceneAndDelete();
    void finishDeath();
    void beginIntroCombatLock();
    void endIntroCombatLock();

private:
    QVector<QPointF> m_path;
    int m_targetIndex;
    qreal m_speed;

    int m_maxHp;
    int m_currentHp;
    int m_rewardGold;
    int m_force;
    int m_armor;
    MonsterType m_monsterType;
    bool m_blockedBySoldier;
    bool m_canBeBlockedBySoldier;
    bool m_canBeTargetedByTower;
    bool m_paused;
    bool m_moveTimerWasActiveBeforePause;
    bool m_animationTimerWasActiveBeforePause;
    bool m_slowed;
    qreal m_slowOriginalSpeed;
    int m_slowRemainingMs;
    int m_temporaryArmorBonus;
    int m_armorBonusRemainingMs;
    QColor m_healthBarColor;

    bool m_dead;
    MonsterState m_state;

    QTimer m_moveTimer;
    QTimer m_animationTimer;
    QTimer m_slowTimer;
    QTimer m_armorBonusTimer;
    QVector<QPixmap> m_animationFrames;
    int m_animationFrameIndex;
    bool m_animationLoops;
    bool m_removeAfterAnimation;
    bool m_animationFlipHorizontally;
    bool m_resumeWalkingAfterAnimation;
    bool m_introCombatLocked;
    bool m_introPreviousCanBeBlockedBySoldier;
    bool m_introPreviousCanBeTargetedByTower;
    QString m_currentAnimationName;
    QString m_idleFrameName;
    QGraphicsRectItem *m_healthBarBg;
    QGraphicsRectItem *m_healthBarFill;
};

#endif
