#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <QObject>
#include <QHash>
#include <QString>
#include <QStringList>

class QSoundEffect;

class SoundManager : public QObject
{
    Q_OBJECT

public:
    static SoundManager *instance();

    static void setEffectEnabled(bool enabled);
    static void setMusicEnabled(bool enabled);
    static void setEffectVolume(qreal volume);
    static void setMusicVolume(qreal volume);
    static void preloadCommonEffects();

    static void stopMusic();
    static void stopBattleEffects();
    static void stopSoldiersFighting();
    static void beginSoldierFight();
    static void endSoldierFight();
    static void resetSoldierFightCount();
    static void setBattleEffectsBlocked(bool blocked);
    static void playGameTheme1();
    static void playDesertBattle();
    static void playJungleBattle();

    static void playClickEffect();
    static void playTowerMenu();
    static void playIncomingWave();
    static void playNextWaveReady();
    static void playLoseLife();
    static void playQuestCompleted();
    static void playQuestFailed();
    static void playWinStars();

    static void playTowerBuilding();
    static void playTowerUpdate();
    static void playTowerSell();

    static void playArcherReady();
    static void playArcher2Ready();
    static void playArcher3Ready();
    static void playArrowShoot1();
    static void playArrowShoot2();
    static void playArrowRelease();
    static void playCrossbowReady();
    static void playCrossbowMultishot();
    static void playTotemReady();
    static void playTotemShot();
    static void playTotemSpirits();
    static void playTotemVanish();

    static void playMageTowerReady();
    static void playMageTower2Ready();
    static void playMageTower3Ready();
    static void playMageTowerShot();
    static void playArchmageReady();
    static void playArchmageShot();
    static void playArchmagePrecharge();
    static void playArchmageTwister();
    static void playNecromancerReady();
    static void playNecromancerShot();
    static void playDeathKnightReady();
    static void playDeathKnightTaunt();

    static void playArtilleryReady();
    static void playArtillery2Ready();
    static void playArtillery3Ready();
    static void playBomb();
    static void playEarthquakeReady();
    static void playEarthquakeHit();
    static void playEarthquakeLava();
    static void playEarthquakeDrillIn();
    static void playEarthquakeDrillOut();
    static void playDwaarpAttack();
    static void playMechaReady();
    static void playMechaSpawn();
    static void playMechaWalk();
    static void playMechaOil();

    static void playBarrackReady();
    static void playBarrack2Ready();
    static void playBarrack3Ready();
    static void playAssassinReady();
    static void playBarrackOpendoor();
    static void playBarrackMove();
    static void playRallyPointPlaced();
    static void playReinforcement();
    static void playFireballHit();
    static void playFireballUnleash();
    static void playBossEfreetiEvilLaugh();
    static void playBossEfreetiClapping();
    static void playBossEfreetiDeath();
    static void playBossMonoChestDrum();
    static void playBossMonoChimps1();
    static void playBossMonoChimps2();
    static void playBossMonoDeath();
    static void playShipOpen();
    static void playStageDoorBreak();
    static void playSoldiersFighting();

private:
    explicit SoundManager(QObject *parent = nullptr);

    void playEffectByFile(const QString &fileName);
    void stopEffectByFile(const QString &fileName);
    void playFirstAvailableEffect(const QStringList &fileNames);
    void playMusicByFile(const QString &fileName);
    void playFirstAvailableMusic(const QStringList &fileNames);

    QSoundEffect *effectForFile(const QString &fileName);
    QString resourceFilePath(const QString &fileName) const;
    bool resourceExists(const QString &fileName) const;

private:
    bool m_effectEnabled;
    bool m_musicEnabled;
    qreal m_effectVolume;
    qreal m_musicVolume;
    bool m_battleEffectsBlocked;
    int m_activeSoldierFightCount;

    QHash<QString, QSoundEffect *> m_effects;
    QSoundEffect *m_music;
    QString m_currentMusicFile;
};

#endif
