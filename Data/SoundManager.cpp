#include "Data/SoundManager.h"

#include <QFile>
#include <QSoundEffect>
#include <QUrl>
#include <QtGlobal>

SoundManager *SoundManager::instance()
{
    static SoundManager manager;
    return &manager;
}

SoundManager::SoundManager(QObject *parent)
    : QObject(parent),
      m_effectEnabled(true),
      m_musicEnabled(true),
      m_effectVolume(0.78),
      m_musicVolume(0.20),
      m_battleEffectsBlocked(false),
      m_activeSoldierFightCount(0),
      m_music(new QSoundEffect(this))
{
    m_music->setLoopCount(QSoundEffect::Infinite);
    m_music->setVolume(m_musicVolume);
}

void SoundManager::setEffectEnabled(bool enabled)
{
    SoundManager::instance()->m_effectEnabled = enabled;
}

void SoundManager::setMusicEnabled(bool enabled)
{
    SoundManager *manager = SoundManager::instance();
    manager->m_musicEnabled = enabled;

    if (!enabled) {
        manager->m_music->stop();
    } else if (!manager->m_currentMusicFile.isEmpty()) {
        manager->playMusicByFile(manager->m_currentMusicFile);
    }
}

void SoundManager::setEffectVolume(qreal volume)
{
    SoundManager *manager = SoundManager::instance();
    manager->m_effectVolume = qBound<qreal>(0.0, volume, 1.0);

    for (QSoundEffect *effect : manager->m_effects) {
        if (effect) {
            effect->setVolume(manager->m_effectVolume);
        }
    }
}

void SoundManager::setMusicVolume(qreal volume)
{
    SoundManager *manager = SoundManager::instance();
    manager->m_musicVolume = qBound<qreal>(0.0, volume, 1.0);
    manager->m_music->setVolume(manager->m_musicVolume);
}

void SoundManager::preloadCommonEffects()
{
    SoundManager *manager = SoundManager::instance();

    const QStringList commonEffects = {
        QStringLiteral("Sound_GUIButtonCommon.wav"),
        QStringLiteral("Sound_GUIOpenTowerMenu.wav"),
        QStringLiteral("Sound_WaveIncoming.wav"),
        QStringLiteral("Sound_NextWaveReady.wav"),
        QStringLiteral("Sound_LooseLife.wav"),
        QStringLiteral("Sound_QuestCompleted.wav"),
        QStringLiteral("Sound_QuestFailed.wav"),
        QStringLiteral("Sound_WinStars.wav"),
        QStringLiteral("Sound_TowerBuilding.wav"),
        QStringLiteral("Sound_TowerUpgrade.wav"),
        QStringLiteral("Sound_TowerSell.wav"),
        QStringLiteral("Archer_Ready.wav"),
        QStringLiteral("Archer_Taunt2.wav"),
        QStringLiteral("Mage_Ready.wav"),
        QStringLiteral("Mage_Taunt1.wav"),
        QStringLiteral("Mage_Taunt2.wav"),
        QStringLiteral("Artillery_Ready.wav"),
        QStringLiteral("Artillery_Taunt1.wav"),
        QStringLiteral("Barrack_Ready.wav"),
        QStringLiteral("Barrack_Taunt1.wav"),
        QStringLiteral("Barrack_Taunt2.wav"),
        QStringLiteral("Barrack_Move.wav"),
        QStringLiteral("assassin_taunt_ready.wav"),
        QStringLiteral("Sound_RallyPointPlaced.wav"),
        QStringLiteral("Reinforcements_Event2.wav"),
        QStringLiteral("Sound_FireballHit.wav"),
        QStringLiteral("Sound_FireballUnleash.wav"),
        QStringLiteral("Sound_SoldiersFighting.wav"),
        QStringLiteral("Sound_TowerOpenDoor.wav"),
        QStringLiteral("Sound_ArrowRelease2.wav"),
        QStringLiteral("Sound_ArrowHit2.wav"),
        QStringLiteral("Sound_ArrowHit3.wav"),
        QStringLiteral("Sound_MageShot.wav"),
        QStringLiteral("Sound_Bomb1.wav"),
        QStringLiteral("crossbow_taunt_ready.wav"),
        QStringLiteral("crossbow_multishot.wav"),
        QStringLiteral("axlethrower_taunt_totem1.wav"),
        QStringLiteral("axlethrower_totem_spirits.wav"),
        QStringLiteral("archmage_taunt_ready.wav"),
        QStringLiteral("archmage_attack.wav"),
        QStringLiteral("necromancer_taunt_ready.wav"),
        QStringLiteral("necromancer_attack.wav"),
        QStringLiteral("necromancer_taunt_dknight.wav"),
        QStringLiteral("necromancer_deathknight_taunt_2.wav"),
        QStringLiteral("earthquake_taunt_ready.wav"),
        QStringLiteral("dwaarp_attack.wav"),
        QStringLiteral("dwaarp_drillIn.wav"),
        QStringLiteral("dwaarp_drillOut.wav"),
        QStringLiteral("dwaarp_lavaSmash.wav"),
        QStringLiteral("mecha_taunt_ready.wav"),
        QStringLiteral("mecha_spawn.wav"),
        QStringLiteral("mecha_walk.wav"),
        QStringLiteral("mecha_dropoil.wav"),
        QStringLiteral("boss_efreeti_evillaugh.wav"),
        QStringLiteral("boss_efreeti_clapping.wav"),
        QStringLiteral("boss_efreeti_death.wav"),
        QStringLiteral("boss_mono_chestdrum.wav"),
        QStringLiteral("boss_mono_chimps_1.wav"),
        QStringLiteral("boss_mono_chimps_2.wav"),
        QStringLiteral("boss_mono_death.wav")
    };

    for (const QString &fileName : commonEffects) {
        if (manager->resourceExists(fileName)) {
            manager->effectForFile(fileName);
        }
    }
}

void SoundManager::stopMusic()
{
    SoundManager *manager = SoundManager::instance();
    manager->m_music->stop();
    manager->m_currentMusicFile.clear();
}

void SoundManager::stopBattleEffects()
{
    SoundManager *manager = SoundManager::instance();
    manager->m_battleEffectsBlocked = true;
    manager->m_activeSoldierFightCount = 0;

    for (QSoundEffect *effect : manager->m_effects) {
        if (effect && effect->isPlaying()) {
            effect->stop();
        }
    }
}

void SoundManager::stopSoldiersFighting()
{
    SoundManager *manager = SoundManager::instance();
    manager->m_activeSoldierFightCount = 0;
    manager->stopEffectByFile(QStringLiteral("Sound_SoldiersFighting.wav"));

    QSoundEffect *effect = manager->m_effects.value(QStringLiteral("Sound_SoldiersFighting.wav"), nullptr);
    if (effect) {
        effect->setLoopCount(1);
    }
}

void SoundManager::beginSoldierFight()
{
    SoundManager *manager = SoundManager::instance();
    if (!manager->m_effectEnabled || manager->m_battleEffectsBlocked ||
        !manager->resourceExists(QStringLiteral("Sound_SoldiersFighting.wav"))) {
        return;
    }

    ++manager->m_activeSoldierFightCount;

    QSoundEffect *effect = manager->effectForFile(QStringLiteral("Sound_SoldiersFighting.wav"));
    if (!effect) {
        return;
    }

    effect->setLoopCount(QSoundEffect::Infinite);
    effect->setVolume(manager->m_effectVolume);

    if (!effect->isPlaying()) {
        effect->play();
    }
}

void SoundManager::endSoldierFight()
{
    SoundManager *manager = SoundManager::instance();
    if (manager->m_activeSoldierFightCount > 0) {
        --manager->m_activeSoldierFightCount;
    }

    if (manager->m_activeSoldierFightCount > 0) {
        return;
    }

    manager->m_activeSoldierFightCount = 0;
    manager->stopEffectByFile(QStringLiteral("Sound_SoldiersFighting.wav"));

    QSoundEffect *effect = manager->m_effects.value(QStringLiteral("Sound_SoldiersFighting.wav"), nullptr);
    if (effect) {
        effect->setLoopCount(1);
    }
}

void SoundManager::resetSoldierFightCount()
{
    SoundManager::stopSoldiersFighting();
}

void SoundManager::setBattleEffectsBlocked(bool blocked)
{
    SoundManager::instance()->m_battleEffectsBlocked = blocked;
}

void SoundManager::playGameTheme1()
{
    SoundManager::instance()->playFirstAvailableMusic({
        "Map_Theme_1.wav",
        "savage_music_desert_battle.wav",
        "savage_music_theme.wav"
    });
}

void SoundManager::playDesertBattle()
{
    SoundManager::setBattleEffectsBlocked(false);
    SoundManager::instance()->playFirstAvailableMusic({
        "savage_music_desert_battle.wav",
        "Map_Theme_1.wav"
    });
}

void SoundManager::playJungleBattle()
{
    SoundManager::setBattleEffectsBlocked(false);
    SoundManager::instance()->playFirstAvailableMusic({
        "savage_music_jungle_battle.wav",
        "Map_Theme_1.wav"
    });
}

void SoundManager::playClickEffect()
{
    SoundManager::instance()->playEffectByFile("Sound_GUIButtonCommon.wav");
}

void SoundManager::playTowerMenu()
{
    SoundManager::instance()->playEffectByFile("Sound_GUIOpenTowerMenu.wav");
}

void SoundManager::playIncomingWave()
{
    SoundManager::instance()->playEffectByFile("Sound_WaveIncoming.wav");
}

void SoundManager::playNextWaveReady()
{
    SoundManager::instance()->playEffectByFile("Sound_NextWaveReady.wav");
}

void SoundManager::playLoseLife()
{
    SoundManager::instance()->playEffectByFile("Sound_LooseLife.wav");
}

void SoundManager::playQuestCompleted()
{
    SoundManager::instance()->playEffectByFile("Sound_QuestCompleted.wav");
}

void SoundManager::playQuestFailed()
{
    SoundManager::instance()->playEffectByFile("Sound_QuestFailed.wav");
}

void SoundManager::playWinStars()
{
    SoundManager::instance()->playEffectByFile("Sound_WinStars.wav");
}

void SoundManager::playTowerBuilding()
{
    SoundManager::instance()->playEffectByFile("Sound_TowerBuilding.wav");
}

void SoundManager::playTowerUpdate()
{
    SoundManager::instance()->playEffectByFile("Sound_TowerUpgrade.wav");
}

void SoundManager::playTowerSell()
{
    SoundManager::instance()->playEffectByFile("Sound_TowerSell.wav");
}

void SoundManager::playArcherReady()
{
    SoundManager::instance()->playEffectByFile("Archer_Ready.wav");
}

void SoundManager::playArcher2Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Archer_Taunt1.wav",
        "Archer_Taunt2.wav",
        "Archer_Ready.wav"
    });
}

void SoundManager::playArcher3Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Archer_Taunt2.wav",
        "Archer_Ready.wav"
    });
}

void SoundManager::playArrowShoot1()
{
    SoundManager::instance()->playEffectByFile("Sound_ArrowHit2.wav");
}

void SoundManager::playArrowShoot2()
{
    SoundManager::instance()->playEffectByFile("Sound_ArrowHit3.wav");
}

void SoundManager::playArrowRelease()
{
    SoundManager::instance()->playEffectByFile("Sound_ArrowRelease2.wav");
}

void SoundManager::playCrossbowReady()
{
    SoundManager::instance()->playEffectByFile("crossbow_taunt_ready.wav");
}

void SoundManager::playCrossbowMultishot()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "crossbow_multishot.wav",
        "Sound_ArrowRelease2.wav"
    });
}

void SoundManager::playTotemReady()
{
    SoundManager::instance()->playEffectByFile("axlethrower_taunt_totem1.wav");
}

void SoundManager::playTotemShot()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Sound_ArrowRelease2.wav",
        "axlethrower_totem_spirits.wav"
    });
}

void SoundManager::playTotemSpirits()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "axlethrower_totem_spirits.wav",
        "axlethrower_totem_weakness.wav"
    });
}

void SoundManager::playTotemVanish()
{
    SoundManager::instance()->playEffectByFile("axlethrower_totem_vanish.wav");
}

void SoundManager::playMageTowerReady()
{
    SoundManager::instance()->playEffectByFile("Mage_Ready.wav");
}

void SoundManager::playMageTower2Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Mage_Taunt1.wav",
        "Mage_Ready.wav"
    });
}

void SoundManager::playMageTower3Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Mage_Taunt2.wav",
        "Mage_Taunt1.wav",
        "Mage_Ready.wav"
    });
}

void SoundManager::playMageTowerShot()
{
    SoundManager::instance()->playEffectByFile("Sound_MageShot.wav");
}

void SoundManager::playArchmageReady()
{
    SoundManager::instance()->playEffectByFile("archmage_taunt_ready.wav");
}

void SoundManager::playArchmageShot()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "archmage_attack.wav",
        "Sound_MageShot.wav"
    });
}

void SoundManager::playArchmagePrecharge()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "archmage_precharge.wav",
        "Sound_MageShot.wav"
    });
}

void SoundManager::playArchmageTwister()
{
    SoundManager::instance()->playEffectByFile("archmage_twister.wav");
}

void SoundManager::playNecromancerReady()
{
    SoundManager::instance()->playEffectByFile("necromancer_taunt_ready.wav");
}

void SoundManager::playNecromancerShot()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "necromancer_attack.wav",
        "Sound_MageShot.wav"
    });
}

void SoundManager::playDeathKnightReady()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "necromancer_taunt_dknight.wav",
        "necromancer_deathknight_taunt_2.wav"
    });
}

void SoundManager::playDeathKnightTaunt()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "necromancer_deathknight_taunt_2.wav",
        "necromancer_taunt_dknight.wav"
    });
}

void SoundManager::playArtilleryReady()
{
    SoundManager::instance()->playEffectByFile("Artillery_Ready.wav");
}

void SoundManager::playArtillery2Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Artillery_Taunt1.wav",
        "Artillery_Ready.wav"
    });
}

void SoundManager::playArtillery3Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Artillery_Taunt2.wav",
        "Artillery_Taunt1.wav",
        "Artillery_Ready.wav"
    });
}

void SoundManager::playBomb()
{
    SoundManager::instance()->playEffectByFile("Sound_Bomb1.wav");
}

void SoundManager::playEarthquakeReady()
{
    SoundManager::instance()->playEffectByFile("earthquake_taunt_ready.wav");
}

void SoundManager::playEarthquakeHit()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "dwaarp_attack.wav",
        "Sound_Bomb1.wav"
    });
}

void SoundManager::playEarthquakeLava()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "dwaarp_lavaSmash.wav",
        "dwaarp_attack.wav",
        "Sound_Bomb1.wav"
    });
}

void SoundManager::playEarthquakeDrillIn()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "dwaarp_drillIn.wav",
        "dwaarp_attack.wav"
    });
}

void SoundManager::playEarthquakeDrillOut()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "dwaarp_drillOut.wav",
        "Sound_Bomb1.wav"
    });
}

void SoundManager::playDwaarpAttack()
{
    playEarthquakeHit();
}

void SoundManager::playMechaReady()
{
    SoundManager::instance()->playEffectByFile("mecha_taunt_ready.wav");
}

void SoundManager::playMechaSpawn()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "mecha_spawn.wav",
        "Sound_Bomb1.wav"
    });
}

void SoundManager::playMechaWalk()
{
    SoundManager::instance()->playEffectByFile("mecha_walk.wav");
}

void SoundManager::playMechaOil()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "mecha_dropoil.wav",
        "mecha_spawn.wav"
    });
}

void SoundManager::playBarrackReady()
{
    SoundManager::instance()->playEffectByFile("Barrack_Ready.wav");
}

void SoundManager::playBarrack2Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Barrack_Taunt1.wav",
        "Barrack_Ready.wav"
    });
}

void SoundManager::playBarrack3Ready()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "Barrack_Taunt2.wav",
        "Barrack_Taunt1.wav",
        "Barrack_Ready.wav"
    });
}

void SoundManager::playAssassinReady()
{
    SoundManager::instance()->playEffectByFile("assassin_taunt_ready.wav");
}

void SoundManager::playBarrackOpendoor()
{
    SoundManager::instance()->playEffectByFile("Sound_TowerOpenDoor.wav");
}

void SoundManager::playBarrackMove()
{
    SoundManager::instance()->playEffectByFile("Barrack_Move.wav");
}

void SoundManager::playRallyPointPlaced()
{
    SoundManager::instance()->playEffectByFile("Sound_RallyPointPlaced.wav");
}

void SoundManager::playReinforcement()
{
    SoundManager::instance()->playEffectByFile("Reinforcements_Event2.wav");
}

void SoundManager::playFireballHit()
{
    SoundManager::instance()->playEffectByFile("Sound_FireballHit.wav");
}

void SoundManager::playFireballUnleash()
{
    SoundManager::instance()->playEffectByFile("Sound_FireballUnleash.wav");
}

void SoundManager::playBossEfreetiEvilLaugh()
{
    SoundManager::instance()->playEffectByFile("boss_efreeti_evillaugh.wav");
}

void SoundManager::playBossEfreetiClapping()
{
    SoundManager::instance()->playEffectByFile("boss_efreeti_clapping.wav");
}

void SoundManager::playBossEfreetiDeath()
{
    SoundManager::instance()->playEffectByFile("boss_efreeti_death.wav");
}

void SoundManager::playBossMonoChestDrum()
{
    SoundManager::instance()->playEffectByFile("boss_mono_chestdrum.wav");
}

void SoundManager::playBossMonoChimps1()
{
    SoundManager::instance()->playEffectByFile("boss_mono_chimps_1.wav");
}

void SoundManager::playBossMonoChimps2()
{
    SoundManager::instance()->playEffectByFile("boss_mono_chimps_2.wav");
}

void SoundManager::playBossMonoDeath()
{
    SoundManager::instance()->playEffectByFile("boss_mono_death.wav");
}

void SoundManager::playShipOpen()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "ship_open.wav",
        "Sound_TowerOpenDoor.wav"
    });
}

void SoundManager::playStageDoorBreak()
{
    SoundManager::instance()->playFirstAvailableEffect({
        "stage_door_break.wav",
        "Sound_Bomb1.wav",
        "Sound_TowerOpenDoor.wav"
    });
}

void SoundManager::playSoldiersFighting()
{
    beginSoldierFight();
}

void SoundManager::playEffectByFile(const QString &fileName)
{
    if (!m_effectEnabled || fileName.isEmpty() || !resourceExists(fileName)) {
        return;
    }

    QSoundEffect *effect = effectForFile(fileName);
    if (!effect) {
        return;
    }

    if (effect->isPlaying()) {
        effect->stop();
    }

    effect->play();
}

void SoundManager::playFirstAvailableEffect(const QStringList &fileNames)
{
    for (const QString &fileName : fileNames) {
        if (resourceExists(fileName)) {
            playEffectByFile(fileName);
            return;
        }
    }
}

void SoundManager::stopEffectByFile(const QString &fileName)
{
    if (fileName.isEmpty() || !m_effects.contains(fileName)) {
        return;
    }

    QSoundEffect *effect = m_effects.value(fileName);
    if (effect && effect->isPlaying()) {
        effect->stop();
    }
}

void SoundManager::playMusicByFile(const QString &fileName)
{
    if (fileName.isEmpty() || !resourceExists(fileName)) {
        return;
    }

    m_currentMusicFile = fileName;

    if (!m_musicEnabled) {
        return;
    }

    const QUrl source = QUrl(QStringLiteral("qrc:/Resources/sound/%1").arg(fileName));

    if (m_music->source() != source) {
        m_music->stop();
        m_music->setSource(source);
    }

    m_music->setLoopCount(QSoundEffect::Infinite);
    m_music->setVolume(m_musicVolume);

    if (!m_music->isPlaying()) {
        m_music->play();
    }
}

void SoundManager::playFirstAvailableMusic(const QStringList &fileNames)
{
    for (const QString &fileName : fileNames) {
        if (resourceExists(fileName)) {
            playMusicByFile(fileName);
            return;
        }
    }
}

QSoundEffect *SoundManager::effectForFile(const QString &fileName)
{
    if (m_effects.contains(fileName)) {
        return m_effects.value(fileName);
    }

    QSoundEffect *effect = new QSoundEffect(this);
    effect->setSource(QUrl(QStringLiteral("qrc:/Resources/sound/%1").arg(fileName)));
    effect->setLoopCount(1);
    effect->setVolume(m_effectVolume);

    m_effects.insert(fileName, effect);
    return effect;
}

QString SoundManager::resourceFilePath(const QString &fileName) const
{
    return QStringLiteral(":/Resources/sound/%1").arg(fileName);
}

bool SoundManager::resourceExists(const QString &fileName) const
{
    return QFile::exists(resourceFilePath(fileName));
}
