#include "Data/AnimationManager.h"

#include "Data/SpriteFrameCache.h"

#include <QDebug>

AnimationManager *AnimationManager::instance()
{
    static AnimationManager manager;
    return &manager;
}

void AnimationManager::clear()
{
    m_clips.clear();
}

void AnimationManager::init()
{
    clear();


    addAnimation("level1_shoot_down",
                 "tower_archer_lvl1_shooter_",
                 3,
                 10,
                 4,
                 40,
                 "tower_archer_lvl1_shooter_0001.png");

    addAnimation("level2_shoot_down",
                 "tower_archer_lvl2_shooter_",
                 3,
                 10,
                 4,
                 40,
                 "tower_archer_lvl2_shooter_0001.png");

    addAnimation("level3_shoot_down",
                 "tower_archer_lvl3_shooter_",
                 3,
                 10,
                 4,
                 40,
                 "tower_archer_lvl3_shooter_0001.png");



    addAnimation("level1_shoot_top",
                 "tower_archer_lvl3_shooter_",
                 11,
                 18,
                 4,
                 40,
                 "tower_archer_lvl3_shooter_0002.png");

    addAnimation("level2_shoot_top",
                 "tower_archer_lvl3_shooter_",
                 11,
                 18,
                 4,
                 40,
                 "tower_archer_lvl3_shooter_0002.png");

    addAnimation("level3_shoot_top",
                 "tower_archer_lvl3_shooter_",
                 11,
                 18,
                 4,
                 40,
                 "tower_archer_lvl3_shooter_0002.png");



    addAnimation("level1_mage_shine",
                 "mage_lvl1_",
                 1,
                 12,
                 4,
                 40);

    addAnimation("level2_mage_shine",
                 "mage_lvl2_",
                 1,
                 12,
                 4,
                 40);

    addAnimation("level3_mage_shine",
                 "mage_lvl3_",
                 1,
                 12,
                 4,
                 40);

    addAnimation("mage_shoot_up",
                 "mage_shooter_",
                 17,
                 29,
                 4,
                 40,
                 "mage_shooter_0001.png");

    addAnimation("mage_shoot_down",
                 "mage_shooter_",
                 3,
                 16,
                 4,
                 40,
                 "mage_shooter_0001.png");




    addAnimation("level1_Artillery_towerBase",
                 "tower_artillery_lvl1_layer1_",
                 1,
                 35,
                 4,
                 40,
                 "tower_artillery_lvl1_layer1_0001.png");

    addAnimation("level1_Artillery_leftShooter_hold",
                 "tower_artillery_lvl1_layer2_",
                 1,
                 17,
                 4,
                 40);

    addAnimation("level1_Artillery_rightShooter",
                 "tower_artillery_lvl1_layer3_",
                 1,
                 35,
                 4,
                 40,
                 "tower_artillery_lvl1_layer3_0001.png");

    addAnimation("level1_Artillery_barrel",
                 "tower_artillery_lvl1_layer4_",
                 1,
                 35,
                 4,
                 40,
                 "tower_artillery_lvl1_layer4_0001.png");

    addAnimation("level1_Artillery_smoke",
                 "tower_artillery_lvl1_layer5_",
                 1,
                 35,
                 4,
                 40,
                 "tower_artillery_lvl1_layer5_0001.png");

    addAnimation("level1_Artillery_c4",
                 "tower_artillery_lvl1_layer6_",
                 18,
                 35,
                 4,
                 40,
                 "tower_artillery_lvl1_layer6_0001.png");

    addAnimation("level1_Artillery_leftShooter_throw",
                 "tower_artillery_lvl1_layer2_",
                 18,
                 35,
                 4,
                 40,
                 "tower_artillery_lvl1_layer2_0001.png");

    addAnimation("bomb",
                 "explosion_air_",
                 1,
                 17,
                 4,
                 40);

    addAnimation("explosion_Artillery",
                 "states_small_",
                 22,
                 32,
                 4,
                 40);





    addAnimation("Thug_death",
                 "desertThug_",
                 89,
                 106,
                 4,
                 40);

    addAnimation("Thug_runup",
                 "desertThug_",
                 23,
                 44,
                 4,
                 40);

    addAnimation("Thug_rundown",
                 "desertThug_",
                 45,
                 66,
                 4,
                 40);

    addAnimation("Thug_runleft",
                 "desertThug_",
                 1,
                 22,
                 4,
                 40);

    addAnimation("Thug_runright",
                 "desertThug_",
                 1,
                 22,
                 4,
                 40);

    addAnimation("Thug_attack",
                 "desertThug_",
                 67,
                 88,
                 4,
                 40);

    addAnimation("Raider_death",
                 "desertRaider_",
                 89,
                 106,
                 4,
                 40);

    addAnimation("Raider_runup",
                 "desertRaider_",
                 23,
                 44,
                 4,
                 40);

    addAnimation("Raider_rundown",
                 "desertRaider_",
                 45,
                 66,
                 4,
                 40);

    addAnimation("Raider_runleft",
                 "desertRaider_",
                 1,
                 22,
                 4,
                 40);

    addAnimation("Raider_runright",
                 "desertRaider_",
                 1,
                 22,
                 4,
                 40);

    addAnimation("Raider_attack",
                 "desertRaider_",
                 67,
                 88,
                 4,
                 40);

    addAnimation("Wolf_death",
                 "desertWolf_",
                 69,
                 86,
                 4,
                 40);

    addAnimation("Wolf_runup",
                 "desertWolf_",
                 11,
                 30,
                 4,
                 40);

    addAnimation("Wolf_runleft",
                 "desertWolf_",
                 1,
                 10,
                 4,
                 40);

    addAnimation("Wolf_rundown",
                 "desertWolf_",
                 1,
                 10,
                 4,
                 40);

    addAnimation("Wolf_runright",
                 "desertWolf_",
                 1,
                 10,
                 4,
                 40);

    addAnimation("Wolf_attack",
                 "desertWolf_",
                 31,
                 43,
                 4,
                 40);

    addAnimation("Immortal_attack",
                 "desertImmortal_",
                 67,
                 88,
                 4,
                 40);

    addAnimation("Immortal_death",
                 "desertImmortal_",
                 89,
                 124,
                 4,
                 40);

    addAnimation("Immortal_runup",
                 "desertImmortal_",
                 23,
                 44,
                 4,
                 40);

    addAnimation("Immortal_rundown",
                 "desertImmortal_",
                 45,
                 66,
                 4,
                 40);

    addAnimation("Immortal_runleft",
                 "desertImmortal_",
                 1,
                 22,
                 4,
                 40);

    addAnimation("Immortal_runright",
                 "desertImmortal_",
                 1,
                 22,
                 4,
                 40);

    addAnimation("Fallen_attack",
                 "fallen_",
                 48,
                 69,
                 4,
                 40);

    addAnimation("Fallen_death",
                 "fallen_",
                 70,
                 110,
                 4,
                 40);

    addAnimation("Fallen_runup",
                 "fallen_",
                 17,
                 32,
                 4,
                 40);

    addAnimation("Fallen_rundown",
                 "fallen_",
                 32,
                 47,
                 4,
                 40);

    addAnimation("Fallen_runleft",
                 "fallen_",
                 1,
                 16,
                 4,
                 40);

    addAnimation("Fallen_runright",
                 "fallen_",
                 1,
                 16,
                 4,
                 40);

    addAnimation("Fallen_birth",
                 "fallen_",
                 114,
                 146,
                 4,
                 40);

    addAnimation("WaspHornet_death",
                 "wasp_hornet_",
                 43,
                 52,
                 4,
                 100);

    addAnimation("WaspHornet_runup",
                 "wasp_hornet_",
                 15,
                 29,
                 4,
                 40);

    addAnimation("WaspHornet_rundown",
                 "wasp_hornet_",
                 30,
                 42,
                 4,
                 40);

    addAnimation("WaspHornet_runleft",
                 "wasp_hornet_",
                 1,
                 14,
                 4,
                 40);

    addAnimation("WaspHornet_runright",
                 "wasp_hornet_",
                 1,
                 14,
                 4,
                 40);

    addAnimation("Scorpion_attack",
                 "scorpion_",
                 27,
                 69,
                 4,
                 40);

    addAnimation("Scorpion_death",
                 "scorpion_",
                 70,
                 99,
                 4,
                 40);

    addAnimation("Scorpion_runup",
                 "scorpion_",
                 10,
                 18,
                 4,
                 40);

    addAnimation("Scorpion_rundown",
                 "scorpion_",
                 19,
                 27,
                 4,
                 40);

    addAnimation("Scorpion_runleft",
                 "scorpion_",
                 1,
                 9,
                 4,
                 40);

    addAnimation("Scorpion_runright",
                 "scorpion_",
                 1,
                 9,
                 4,
                 40);

    addAnimation("Executioner_attack",
                 "desertExecutioner_",
                 73,
                 98,
                 4,
                 40);

    addAnimation("Executioner_death",
                 "desertExecutioner_",
                 99,
                 118,
                 4,
                 40);

    addAnimation("Executioner_runup",
                 "desertExecutioner_",
                 49,
                 72,
                 4,
                 50);

    addAnimation("Executioner_rundown",
                 "desertExecutioner_",
                 25,
                 48,
                 4,
                 50);

    addAnimation("Executioner_runleft",
                 "desertExecutioner_",
                 1,
                 24,
                 4,
                 50);

    addAnimation("Executioner_runright",
                 "desertExecutioner_",
                 1,
                 24,
                 4,
                 50);

    addAnimation("WaspQueen_death",
                 "wasp_queen_",
                 43,
                 53,
                 4,
                 100);

    addAnimation("WaspQueen_runup",
                 "wasp_queen_",
                 15,
                 29,
                 4,
                 40);

    addAnimation("WaspQueen_rundown",
                 "wasp_queen_",
                 30,
                 42,
                 4,
                 40);

    addAnimation("WaspQueen_runleft",
                 "wasp_queen_",
                 1,
                 14,
                 4,
                 40);

    addAnimation("WaspQueen_runright",
                 "wasp_queen_",
                 1,
                 14,
                 4,
                 40);

addAnimation("Canibal_attack",
             "Canibal_",
             67,
             77,
             4,
             40);
addAnimation("Canibal_death",
             "Canibal_",
             78,
             130,
             4,
             40);
addAnimation("Canibal_runup",
             "Canibal_",
             23,
             44,
             4,
             40);
addAnimation("Canibal_rundown",
             "Canibal_",
             45,
             66,
             4,
             40);
addAnimation("Canibal_runleft",
             "Canibal_",
             1,
             22,
             4,
             40);
addAnimation("Canibal_runright",
             "Canibal_",
             1,
             22,
             4,
             40);

addAnimation("Gorilla_attack",
             "Gorilla_",
             73,
             126,
             4,
             40);
addAnimation("Gorilla_death",
             "Gorilla_",
             127,
             160,
             4,
             40);
addAnimation("Gorilla_runup",
             "Gorilla_",
             26,
             49,
             4,
             40);
addAnimation("Gorilla_rundown",
             "Gorilla_",
             50,
             72,
             4,
             40);
addAnimation("Gorilla_runleft",
             "Gorilla_",
             1,
             25,
             4,
             40);
addAnimation("Gorilla_runright",
             "Gorilla_",
             1,
             25,
             4,
             40);

addAnimation("Hunter_attack",
             "CanibalHunter_",
             67,
             89,
             4,
             40);
addAnimation("Hunter_death",
             "CanibalHunter_",
             106,
             138,
             4,
             40);
addAnimation("Hunter_runup",
             "CanibalHunter_",
             23,
             44,
             4,
             40);
addAnimation("Hunter_rundown",
             "CanibalHunter_",
             45,
             66,
             4,
             40);
addAnimation("Hunter_runleft",
             "CanibalHunter_",
             1,
             22,
             4,
             40);
addAnimation("Hunter_runright",
             "CanibalHunter_",
             1,
             22,
             4,
             40);

addAnimation("Priest_attack",
             "CanibalShamanPriest_",
             67,
             150,
             4,
             20);
addAnimation("Priest_death",
             "CanibalShamanPriest_",
             160,
             176,
             4,
             40);
addAnimation("Priest_runup",
             "CanibalShamanPriest_",
             23,
             44,
             4,
             40);
addAnimation("Priest_rundown",
             "CanibalShamanPriest_",
             45,
             66,
             4,
             40);
addAnimation("Priest_runleft",
             "CanibalShamanPriest_",
             1,
             22,
             4,
             40);
addAnimation("Priest_runright",
             "CanibalShamanPriest_",
             1,
             22,
             4,
             40);

addAnimation("Shaman_attack",
             "CanibalShamanMagic_",
             127,
             150,
             4,
             40);
addAnimation("Shaman_death",
             "CanibalShamanMagic_",
             171,
             177,
             4,
             40);
addAnimation("Shaman_runup",
             "CanibalShamanMagic_",
             23,
             44,
             4,
             40);
addAnimation("Shaman_rundown",
             "CanibalShamanMagic_",
             45,
             66,
             4,
             40);
addAnimation("Shaman_runleft",
             "CanibalShamanMagic_",
             1,
             22,
             4,
             40);
addAnimation("Shaman_runright",
             "CanibalShamanMagic_",
             1,
             22,
             4,
             40);

addAnimation("Shield_attack",
             "CanibalShamanShield_",
             67,
             90,
             4,
             20);
addAnimation("Shield_death",
             "CanibalShamanShield_",
             100,
             118,
             4,
             40);
addAnimation("Shield_runup",
             "CanibalShamanShield_",
             23,
             44,
             4,
             40);
addAnimation("Shield_rundown",
             "CanibalShamanShield_",
             45,
             66,
             4,
             40);
addAnimation("Shield_runleft",
             "CanibalShamanShield_",
             1,
             22,
             4,
             40);
addAnimation("Shield_runright",
             "CanibalShamanShield_",
             1,
             22,
             4,
             40);

addAnimation("WingRider_attack",
             "CanibalWingRider_",
             43,
             53,
             4,
             20);
addAnimation("WingRider_death",
             "CanibalWingRiderDeath_",
             1,
             16,
             4,
             40);
addAnimation("WingRider_runup",
             "CanibalWingRider_",
             15,
             28,
             4,
             40);
addAnimation("WingRider_rundown",
             "CanibalWingRider_",
             29,
             42,
             4,
             40);
addAnimation("WingRider_runleft",
             "CanibalWingRider_",
             1,
             14,
             4,
             40);
addAnimation("WingRider_runright",
             "CanibalWingRider_",
             1,
             14,
             4,
             40);

    SpriteFrameCache *undergroundCache = SpriteFrameCache::instance();
    if (undergroundCache->contains(QStringLiteral("SaurianBlazefang_0001.png"))) {
        addAnimation("Blazefang_runleft", "SaurianBlazefang_", 1, 21, 4, 40);
        addAnimation("Blazefang_runright", "SaurianBlazefang_", 1, 21, 4, 40);
        addAnimation("Blazefang_runup", "SaurianBlazefang_", 23, 43, 4, 40);
        addAnimation("Blazefang_rundown", "SaurianBlazefang_", 45, 65, 4, 40);
        addAnimation("Blazefang_attack", "SaurianBlazefang_", 67, 95, 4, 40);
        addAnimation("Blazefang_death", "SaurianBlazefang_", 187, 203, 4, 40);
    }

    if (undergroundCache->contains(QStringLiteral("SaurianBroodguard_0001.png"))) {
        addAnimation("Broodguard_runleft", "SaurianBroodguard_", 1, 21, 4, 40);
        addAnimation("Broodguard_runright", "SaurianBroodguard_", 1, 21, 4, 40);
        addAnimation("Broodguard_runup", "SaurianBroodguard_", 23, 43, 4, 40);
        addAnimation("Broodguard_rundown", "SaurianBroodguard_", 45, 65, 4, 40);
        addAnimation("Broodguard_attack", "SaurianBroodguard_", 67, 95, 4, 40);
        addAnimation("Broodguard_death", "SaurianBroodguard_", 97, 114, 4, 40);
    }

    if (undergroundCache->contains(QStringLiteral("SaurianElite_0001.png"))) {
        addAnimation("Elite_runleft", "SaurianElite_", 1, 21, 4, 40);
        addAnimation("Elite_runright", "SaurianElite_", 1, 21, 4, 40);
        addAnimation("Elite_runup", "SaurianElite_", 23, 43, 4, 40);
        addAnimation("Elite_rundown", "SaurianElite_", 45, 65, 4, 40);
        addAnimation("Elite_attack", "SaurianElite_", 67, 123, 4, 40);
        addAnimation("Elite_death", "SaurianElite_", 126, 143, 4, 40);
    }

    if (undergroundCache->contains(QStringLiteral("SaurianMyrmidon_0001.png"))) {
        addAnimation("Myrmidon_runleft", "SaurianMyrmidon_", 1, 21, 4, 40);
        addAnimation("Myrmidon_runright", "SaurianMyrmidon_", 1, 21, 4, 40);
        addAnimation("Myrmidon_runup", "SaurianMyrmidon_", 23, 43, 4, 40);
        addAnimation("Myrmidon_rundown", "SaurianMyrmidon_", 45, 65, 4, 40);
        addAnimation("Myrmidon_attack", "SaurianMyrmidon_", 67, 85, 4, 40);
        addAnimation("Myrmidon_death", "SaurianMyrmidon_", 87, 104, 4, 40);
    }

    if (undergroundCache->contains(QStringLiteral("SaurianNightscale_0001.png"))) {
        addAnimation("Nightscale_runleft", "SaurianNightscale_", 1, 21, 4, 40);
        addAnimation("Nightscale_runright", "SaurianNightscale_", 1, 21, 4, 40);
        addAnimation("Nightscale_runup", "SaurianNightscale_", 23, 43, 4, 40);
        addAnimation("Nightscale_rundown", "SaurianNightscale_", 45, 65, 4, 40);
        addAnimation("Nightscale_attack", "SaurianNightscale_", 67, 98, 4, 40);
        addAnimation("Nightscale_death", "SaurianNightscale_", 125, 144, 4, 40);
    }

    if (undergroundCache->contains(QStringLiteral("SaurianQuetzal_0001.png"))) {
        addAnimation("Quetzal_runleft", "SaurianQuetzal_", 1, 13, 4, 40);
        addAnimation("Quetzal_runright", "SaurianQuetzal_", 1, 21, 4, 40);
        addAnimation("Quetzal_runup", "SaurianQuetzal_", 15, 27, 4, 40);
        addAnimation("Quetzal_rundown", "SaurianQuetzal_", 28, 41, 4, 40);
        addAnimation("Quetzal_attack", "SaurianQuetzal_", 43, 65, 4, 40);
        addAnimation("Quetzal_death", "SaurianQuetzal_", 65, 83, 4, 40);
    }



    SpriteFrameCache *bossCanibalCache = SpriteFrameCache::instance();
    if (bossCanibalCache->contains(QStringLiteral("CanibalBoos_0001.png"))) {
        addAnimation("Boss_Canibal_runleft",
                     "CanibalBoos_",
                     1,
                     31,
                     4,
                     40);
        addAnimation("Boss_Canibal_runright",
                     "CanibalBoos_",
                     1,
                     31,
                     4,
                     40);
        addAnimation("Boss_Canibal_runup",
                     "CanibalBoos_",
                     1,
                     31,
                     4,
                     40);
        addAnimation("Boss_Canibal_rundown",
                     "CanibalBoos_",
                     33,
                     62,
                     4,
                     40);
        addAnimation("Boss_Canibal_attack",
                     "CanibalBoos_",
                     65,
                     91,
                     4,
                     40);
        addAnimation("Boss_Canibal_skill_before",
                     "CanibalBoos_",
                     92,
                     143,
                     4,
                     100);
        addAnimation("Boss_Canibal_jump",
                     "CanibalBoos_",
                     184,
                     197,
                     4,
                     40);
        addAnimation("Boss_Canibal_skill",
                     "CanibalBoos_",
                     197,
                     242,
                     4,
                     40);
        addAnimation("Boss_Canibal_skill_after",
                     "CanibalBoos_",
                     244,
                     252,
                     4,
                     40);
        addAnimation("Boss_Canibal_death",
                     "CanibalBoos_",
                     251,
                     292,
                     4,
                     40);

        addAnimation("CanibalBoos_Offspring_runleft",
                     "CanibalBoos_Offspring_",
                     1,
                     13,
                     4,
                     40);
        addAnimation("CanibalBoos_Offspring_runright",
                     "CanibalBoos_Offspring_",
                     1,
                     13,
                     4,
                     40);
        addAnimation("CanibalBoos_Offspring_runup",
                     "CanibalBoos_Offspring_",
                     1,
                     13,
                     4,
                     40);
        addAnimation("CanibalBoos_Offspring_rundown",
                     "CanibalBoos_Offspring_",
                     15,
                     27,
                     4,
                     40);
        addAnimation("CanibalBoos_Offspring_attack",
                     "CanibalBoos_Offspring_",
                     29,
                     53,
                     4,
                     40);
        addAnimation("CanibalBoos_Offspring_death",
                     "CanibalBoos_Offspring_",
                     56,
                     70,
                     4,
                     40);
    }

    addAnimation("Tremor_runleft",
                 "tremor_",
                 1,
                 14,
                 4,
                 40);

    addAnimation("Tremor_runright",
                 "tremor_",
                 1,
                 14,
                 4,
                 40);

    addAnimation("Tremor_runup",
                 "tremor_",
                 15,
                 28,
                 4,
                 40);

    addAnimation("Tremor_rundown",
                 "tremor_",
                 29,
                 42,
                 4,
                 40);

    addAnimation("Tremor_death",
                 "tremor_",
                 83,
                 95,
                 4,
                 40);

    addAnimation("Tremor_attack",
                 "tremor_",
                 43,
                 61,
                 4,
                 40);

    addAnimation("Tremor_out",
                 "tremor_",
                 64,
                 75,
                 4,
                 40);

    addAnimation("Tremor_in",
                 "tremor_",
                 75,
                 82,
                 4,
                 40);

    addAnimation("Munra_skill",
                 "desertMunra_",
                 122,
                 163,
                 4,
                 40);

    addAnimation("Munra_attack",
                 "desertMunra_",
                 73,
                 120,
                 4,
                 40);

    addAnimation("Munra_death",
                 "desertMunra_",
                 165,
                 200,
                 4,
                 40);

    addAnimation("Munra_runup",
                 "desertMunra_",
                 25,
                 47,
                 4,
                 40);

    addAnimation("Munra_rundown",
                 "desertMunra_",
                 49,
                 71,
                 4,
                 40);

    addAnimation("Munra_runleft",
                 "desertMunra_",
                 1,
                 23,
                 4,
                 40);

    addAnimation("Munra_runright",
                 "desertMunra_",
                 1,
                 23,
                 4,
                 40);

    SpriteFrameCache *monsterCache = SpriteFrameCache::instance();
    if (monsterCache->contains(QStringLiteral("Boss_Efreeti_0001.png"))) {
        addAnimation("Boss_Efreeti_runleft",
                     "Boss_Efreeti_",
                     1,
                     25,
                     4,
                     40);

        addAnimation("Boss_Efreeti_runright",
                     "Boss_Efreeti_",
                     1,
                     25,
                     4,
                     40);

        addAnimation("Boss_Efreeti_runup",
                     "Boss_Efreeti_",
                     1,
                     25,
                     4,
                     40);

        addAnimation("Boss_Efreeti_rundown",
                     "Boss_Efreeti_",
                     26,
                     50,
                     4,
                     40);

        addAnimation("Boss_Efreeti_attack",
                     "Boss_Efreeti_",
                     53,
                     89,
                     4,
                     40);

        addAnimation("Boss_Efreeti_skill",
                     "Boss_Efreeti_",
                     91,
                     127,
                     4,
                     100);

        addAnimation("Boss_Efreeti_death",
                     "Boss_Efreeti_",
                     130,
                     211,
                     4,
                     40);

        addAnimation("Boss_Efreeti_cloud",
                     "Boss_Efreeti_Cloud_",
                     1,
                     11,
                     4,
                     40);
    }

    if (monsterCache->contains(QStringLiteral("desertEfreeti_0001.png"))) {
        addAnimation("Efreeti_runleft",
                     "desertEfreeti_",
                     1,
                     11,
                     4,
                     40);

        addAnimation("Efreeti_runright",
                     "desertEfreeti_",
                     1,
                     11,
                     4,
                     40);

        addAnimation("Efreeti_runup",
                     "desertEfreeti_",
                     1,
                     11,
                     4,
                     40);

        addAnimation("Efreeti_rundown",
                     "desertEfreeti_",
                     13,
                     23,
                     4,
                     40);

        addAnimation("Efreeti_attack",
                     "desertEfreeti_",
                     25,
                     46,
                     4,
                     40);

        addAnimation("Efreeti_death",
                     "desertEfreeti_",
                     47,
                     61,
                     4,
                     40);
    }



    addAnimation("level1_barracksSoilder_run",
                 "soldier_lvl1_",
                 2,
                 6,
                 4,
                 40);

    addAnimation("level1_barracksSoilder_attack",
                 "soldier_lvl1_",
                 7,
                 17,
                 4,
                 40,
                 "soldier_lvl1_0001.png");

    addAnimation("level1_barracksSoilder_dead",
                 "soldier_lvl1_",
                 18,
                 23,
                 4,
                 40);

    addAnimation("level1_barracks_opendoor",
                 "tower_barracks_lvl1_layer2_",
                 1,
                 25,
                 4,
                 40,
                 "tower_barracks_lvl1_layer2_0001.png");

    addAnimation("level2_barracksSoilder_run",
                 "soldier_lvl2_",
                 2,
                 6,
                 4,
                 40);

    addAnimation("level2_barracksSoilder_attack",
                 "soldier_lvl2_",
                 7,
                 17,
                 4,
                 40,
                 "soldier_lvl2_0001.png");

    addAnimation("level2_barracksSoilder_dead",
                 "soldier_lvl2_",
                 18,
                 23,
                 4,
                 40);

    addAnimation("level2_barracks_opendoor",
                 "tower_barracks_lvl2_layer2_",
                 1,
                 25,
                 4,
                 40,
                 "tower_barracks_lvl2_layer2_0001.png");

    addAnimation("level3_barracksSoilder_run",
                 "soldier_lvl3_",
                 2,
                 6,
                 4,
                 40);

    addAnimation("level3_barracksSoilder_attack",
                 "soldier_lvl3_",
                 7,
                 17,
                 4,
                 40,
                 "soldier_lvl3_0001.png");

    addAnimation("level3_barracksSoilder_dead",
                 "soldier_lvl3_",
                 18,
                 23,
                 4,
                 40);

    addAnimation("level3_barracks_opendoor",
                 "tower_barracks_lvl3_layer2_",
                 1,
                 25,
                 4,
                 40,
                 "tower_barracks_lvl3_layer2_0001.png");

    addAnimation("level4_barracks_opendoor",
                 "tower_assasins_layer2_",
                 1,
                 24,
                 4,
                 40,
                 "tower_assasins_layer2_0001.png");

    addAnimation("level5_barracks_opendoor",
                 "tower_templars_layer2_",
                 1,
                 4,
                 4,
                 40,
                 "tower_templars_layer2_0001.png");

    addAnimation("level5_barracks_fire",
                 "TemplarTower_Fire_",
                 1,
                 11,
                 4,
                 40);

    addAnimation("Assassin_run",
                 "Soldier_Assassin_",
                 2,
                 6,
                 4,
                 40);

    addAnimation("Assassin_attack",
                 "Soldier_Assassin_",
                 7,
                 17,
                 4,
                 40,
                 "Soldier_Assassin_0001.png");

    addAnimation("Assassin_dead",
                 "Soldier_Assassin_",
                 69,
                 76,
                 4,
                 40);

    addAnimation("Assassin_skill1",
                 "Soldier_Assassin_",
                 19,
                 43,
                 4,
                 40);

    addAnimation("Assassin_skill2",
                 "Soldier_Assassin_",
                 44,
                 69,
                 4,
                 40);

    addAnimation("Templar_run",
                 "Templar_",
                 3,
                 7,
                 4,
                 40);

    addAnimation("Templar_attack",
                 "Templar_",
                 7,
                 36,
                 4,
                 40,
                 "Templar_0001.png");

    addAnimation("Templar_dead",
                 "Templar_",
                 94,
                 103,
                 4,
                 40);

    addAnimation("Templar_skill1",
                 "Templar_",
                 61,
                 94,
                 4,
                 40);

    addAnimation("Templar_skill2",
                 "Templar_",
                 36,
                 60,
                 4,
                 40);



    addAnimation("ArchMageGuy_up",
                 "ArchMageGuy_",
                 3,
                 30,
                 4,
                 40,
                 "ArchMageGuy_0001.png");

    addAnimation("ArchMageGuy_down",
                 "ArchMageGuy_",
                 31,
                 60,
                 4,
                 40,
                 "ArchMageGuy_0002.png");

    addAnimation("ArchMageTwister_create",
                 "ArchMageTwister_",
                 1,
                 9,
                 4,
                 40);

    addAnimation("ArchMageTwister_twist",
                 "ArchMageTwister_",
                 9,
                 15,
                 4,
                 40);

    addAnimation("ArchMageTwister_end",
                 "ArchMageTwister_",
                 16,
                 24,
                 4,
                 40);

    addAnimation("proy_archbolt",
                 "proy_archbolt_",
                 1,
                 10,
                 4,
                 40);

    addAnimation("NecromancerTower_Effect",
                 "NecromancerTowerEffect_",
                 1,
                 15,
                 4,
                 40);

    addAnimation("NecomancerMage_shoot_up",
                 "NecomancerMage_",
                 32,
                 62,
                 4,
                 40,
                 "NecomancerMage_0002.png");

    addAnimation("NecomancerMage_shoot_down",
                 "NecomancerMage_",
                 3,
                 31,
                 4,
                 40,
                 "NecomancerMage_0003.png");

    addAnimation("NecrBolt",
                 "necromancer_bolt_",
                 1,
                 10,
                 4,
                 40);

    addAnimation("DK_run",
                 "NecromancerDeathKnight_",
                 1,
                 6,
                 4,
                 40,
                 "NecromancerDeathKnight_0001.png");

    addAnimation("DK_attack",
                 "NecromancerDeathKnight_",
                 7,
                 23,
                 4,
                 40,
                 "NecromancerDeathKnight_0001.png");

    addAnimation("DK_birth",
                 "NecromancerDeathKnight_",
                 25,
                 46,
                 4,
                 40,
                 "NecromancerDeathKnight_0001.png");

    addAnimation("DK_death",
                 "NecromancerDeathKnight_",
                 48,
                 63,
                 4,
                 40);

    addAnimation("DK_aura",
                 "NecromancerDeathKnight_Aura_",
                 1,
                 29,
                 4,
                 40);

    addAnimation("skeleton_death",
                 "skeleton_",
                 36,
                 54,
                 4,
                 40);

    addAnimation("skeleton_birth",
                 "skeleton_",
                 60,
                 92,
                 4,
                 40,
                 "skeleton_0001.png");

    addAnimation("skeleton_attack",
                 "skeleton_",
                 17,
                 33,
                 4,
                 40);

    addAnimation("skeleton_run",
                 "skeleton_",
                 1,
                 16,
                 4,
                 40);

    addAnimation("CossbowHunter_shooter_down",
                 "CossbowHunter_shooter_",
                 2,
                 14,
                 4,
                 20,
                 "CossbowHunter_shooter_0001.png");

    addAnimation("CossbowHunter_shooter_up",
                 "CossbowHunter_shooter_",
                 17,
                 31,
                 4,
                 20,
                 "CossbowHunter_shooter_0017.png");

    addAnimation("CossbowHunter_shooter_skill_down",
                 "CossbowHunter_shooter_",
                 34,
                 53,
                 4,
                 20);

    addAnimation("CossbowHunter_shooter_skill_up",
                 "CossbowHunter_shooter_",
                 56,
                 71,
                 4,
                 20,
                 "CossbowHunter_shooter_0017.png");

    addAnimation("CossbowHunter_hawk",
                 "CossbowHunter_hawk_",
                 1,
                 145,
                 4,
                 50);

    addAnimation("TotemTower_EyesDown",
                 "TotemTower_EyesDown_",
                 1,
                 25,
                 4,
                 40);

    addAnimation("TotemTower_Shooter_down",
                 "TotemTower_Shooter_",
                 1,
                 16,
                 4,
                 40,
                 "TotemTower_Shooter_0001.png");

    addAnimation("TotemTower_Shooter_up",
                 "TotemTower_Shooter_",
                 23,
                 44,
                 4,
                 40,
                 "TotemTower_Shooter_0023.png");

    addAnimation("TotemTower_RedTotem",
                 "TotemTower_RedTotem_",
                 1,
                 29,
                 4,
                 40);

    addAnimation("TotemTower_VioletTotem",
                 "TotemTower_VioletTotem_",
                 1,
                 29,
                 4,
                 100);

    addAnimation("EarthquakeTower_operation_down",
                 "EarthquakeTower_",
                 1,
                 25,
                 4,
                 40);

    addAnimation("EarthquakeTower_operation_up",
                 "EarthquakeTower_",
                 26,
                 50,
                 4,
                 40,
                 "EarthquakeTower_0001.png");

    addAnimation("EarthquakeTower_drilling",
                 "EarthquakeTower_",
                 67,
                 102,
                 4,
                 40,
                 "EarthquakeTower_0001.png");

    addAnimation("EarthquakeTower_drill",
                 "EarthquakeTower_drill_",
                 1,
                 26,
                 4,
                 40);

    addAnimation("EarthquakeTower_glow",
                 "EarthquakeTower_Glow_",
                 1,
                 25,
                 4,
                 40);

    addAnimation("EarthquakeTower_light",
                 "EarthquakeTower_lights_",
                 1,
                 8,
                 4,
                 40,
                 "EarthquakeTower_lights_0001.png");

    addAnimation("EarthquakeTower_hitsmoke",
                 "EarthquakeTower_HitSmoke_",
                 1,
                 15,
                 4,
                 40);

    addAnimation("MechsTower_layer3",
                 "tower_mechs_layer3_",
                 1,
                 8,
                 4,
                 40);

    addAnimation("MechsTower_layer4",
                 "tower_mechs_layer4_",
                 1,
                 8,
                 4,
                 40);

    addAnimation("MechsTower_layer6",
                 "tower_mechs_layer6_",
                 1,
                 27,
                 4,
                 40);

    addAnimation("MechsTower_layer7",
                 "tower_mechs_layer7_",
                 1,
                 27,
                 4,
                 40);

    addAnimation("MechsTower_layer8",
                 "tower_mechs_layer8_",
                 1,
                 42,
                 4,
                 40);

    addAnimation("MechsTower_layer9",
                 "tower_mechs_layer9_",
                 1,
                 23,
                 4,
                 40);

    addAnimation("Mecha_walk",
                 "Mecha_",
                 1,
                 21,
                 4,
                 30,
                 "Mecha_0001.png");

    addAnimation("Mecha_attack",
                 "Mecha_",
                 24,
                 68,
                 4,
                 30,
                 "Mecha_0001.png");

    addAnimation("Mecha_shoot",
                 "Mecha_",
                 75,
                 105,
                 4,
                 30,
                 "Mecha_0001.png");

    addAnimation("Mecha_shit",
                 "Mecha_",
                 106,
                 143,
                 4,
                 30,
                 "Mecha_0001.png");

    addAnimation("Mecha_shitting",
                 "Mecha_Shitting_",
                 122,
                 143,
                 4,
                 30,
                 "Mecha_Shitting_0001.png");

    addAnimation("Mecha_missile",
                 "mech_missile_",
                 106,
                 143,
                 4,
                 30);

    addAnimation("MechaBomb",
                 "explosion_air_",
                 1,
                 17,
                 4,
                 40);

    addAnimationReverse("MechsTower_layer3_r",
                        "tower_mechs_layer3_",
                        8,
                        1,
                        4,
                        40);

    addAnimationReverse("MechsTower_layer4_r",
                        "tower_mechs_layer4_",
                        8,
                        1,
                        4,
                        40);

    addAnimation("reinforce1_run",
                 "reinforce_C0_",
                 1,
                 6,
                 4,
                 40);

    addAnimation("reinforce1_attack",
                 "reinforce_C0_",
                 7,
                 17,
                 4,
                 40);

    addAnimation("reinforce2_run",
                 "reinforce_B0_",
                 1,
                 6,
                 4,
                 40,
                 "reinforce_B0_0001.png");

    addAnimation("reinforce2_attack",
                 "reinforce_B0_",
                 7,
                 14,
                 4,
                 40,
                 "reinforce_B0_0001.png");


    addAnimation("fireBall_explosion",
                 "fireball_explosion_",
                 1,
                 15,
                 4,
                 60);

    addAnimation("fireBall_fire",
                 "fireball_proyectile_",
                 1,
                 5,
                 4,
                 40);

    addAnimation("fireBall_smoke",
                 "fireball_particle_",
                 1,
                 4,
                 4,
                 40);


    addAnimation("build_smoke",
                 "effect_buildSmoke_",
                 1,
                 10,
                 4,
                 40);

    addAnimation("sell_smoke",
                 "effect_sellSmoke_",
                 1,
                 11,
                 4,
                 40);


    addAnimation("rally_flag",
                 "rally_feedback_",
                 1,
                 30,
                 4,
                 40);

addAnimation("Stage4_ship_door",
             "Stage4_ShipDoor_",
             1,
             9,
             4,
             100,
             "Stage4_ShipDoor_0009.png");

addAnimation("Stage5_door_break",
             "Stage5_door_",
             1,
             36,
             4,
             40,
             "Stage5_door_0036.png");

addAnimation("Stage5_door_eyes",
             "Stage5_door_eyes_",
             1,
             94,
             4,
             40);

addAnimation("Stage5_door_stones",
             "Stage5_door_stones_",
             1,
             41,
             4,
             40);

addAnimation("Stage5_door_smoke",
             "Stage5_door_smoke_",
             1,
             13,
             4,
             40);

if (SpriteFrameCache::instance()->contains(QStringLiteral("Stage10_Tower_0001.png"))) {
    addAnimation("Stage10_tower",
                 "Stage10_Tower_",
                 1,
                 31,
                 4,
                 70,
                 "Stage10_Tower_0031.png");
}
addAnimation("Stage4_mermaid",
             "Stage4_Mermaid_",
             1,
             110,
             4,
             70,
             "Stage4_Mermaid_0001.png");

addAnimation("Stage4_parrot1",
             "Parrot1_",
             1,
             138,
             4,
             40,
             "Parrot1_0001.png");

addAnimation("Stage4_parrot2",
             "Parrot2_",
             1,
             136,
             4,
             40,
             "Parrot2_0001.png");

addAnimation("Stage4_parrot3",
             "Parrot3_",
             1,
             136,
             4,
             40,
             "Parrot3_0001.png");

addAnimation("Stage4_tucan",
             "Tucan_",
             1,
             36,
             4,
             70,
             "Tucan_0001.png");

addAnimation("Stage4_water_sparks",
             "water_sparks_",
             1,
             14,
             4,
             120,
             "water_sparks_0001.png");

addAnimation("Stage4_big_boat",
             "Stage4_WaterBigBoat_",
             1,
             16,
             4,
             120,
             "Stage4_WaterBigBoat_0001.png");

addAnimation("Stage4_small_boat1",
             "Stage4_WaterSmallBoat1_",
             1,
             16,
             4,
             120,
             "Stage4_WaterSmallBoat1_0001.png");

addAnimation("Stage4_small_boat2",
             "Stage4_WaterSmallBoat2_",
             1,
             16,
             4,
             120,
             "Stage4_WaterSmallBoat2_0001.png");

addAnimation("Stage4_small_boat3",
             "Stage4_WaterSmallBoat3_",
             1,
             16,
             4,
             120,
             "Stage4_WaterSmallBoat3_0001.png");

addAnimation("Stage4_pirate",
             "Stage4_Pirate_",
             1,
             48,
             4,
             110,
             "Stage4_Pirate_0001.png");

addAnimation("Stage4_canon_left",
             "Stage4_CanonLeft_",
             1,
             64,
             4,
             50,
             "Stage4_CanonLeft_0001.png");

addAnimation("Stage4_canon_right",
             "Stage4_CanonRight_",
             1,
             64,
             4,
             50,
             "Stage4_CanonRight_0001.png");

addAnimation("Stage4_cannon_smoke",
             "special_pirate_cannons_smoke_",
             1,
             15,
             4,
             40);

addAnimation("Stage4_ship_smoke",
             "Stage4_Smoke_",
             1,
             16,
             4,
             90,
             "Stage4_Smoke_0001.png");

addAnimation("Stage5_door_eyes_effect",
             "Stage5_door_eyes_effect_",
             1,
             27,
             4,
             40,
             "Stage5_door_eyes_effect_0001.png");

addAnimation("Stage5_door_statue",
             "Stage5_door_statue_",
             1,
             3,
             4,
             200,
             "Stage5_door_statue_0001.png");

addAnimation("Stage5_door_stones_2",
             "Stage5_door_stones_2_",
             1,
             21,
             4,
             40);

addAnimation("Stage5_efreeti_lamp",
             "Boss_Efreeti_Lamp_",
             1,
             13,
             4,
             70,
             "Boss_Efreeti_Lamp_0001.png");

addAnimation("Stage5_boss_explosion_cloud",
             "Boss_Efreeti_ExplosionCloud_",
             1,
             13,
             4,
             50);

addAnimation("Stage5_boss_cloud_bubbles",
             "Boss_Efreeti_CloudBubbles_",
             1,
             11,
             4,
             70);

addAnimation("Stage5_vulture",
             "Stage3_Vulture_",
             1,
             95,
             4,
             60,
             "Stage3_Vulture_0001.png");

addAnimation("Stage5_camel",
             "Stage3_Camel_",
             1,
             28,
             4,
             90,
             "Stage3_Camel_0001.png");

addAnimation("Priest_heal_bolt",
             "CanibalShamanPriestBolt_",
             1,
             10,
             4,
             40);

addAnimation("Shaman_magic_bolt",
             "CanibalShamanMagicBolt_",
             1,
             10,
             4,
             40);

addAnimation("Shaman_magic_buff",
             "buff_magic_",
             1,
             20,
             4,
             40);

}

bool AnimationManager::contains(const QString &name) const
{
    return m_clips.contains(name);
}

const AnimationClip *AnimationManager::animation(const QString &name) const
{
    auto it = m_clips.constFind(name);

    if (it == m_clips.constEnd()) {
        return nullptr;
    }

    return &it.value();
}

bool AnimationManager::addAnimation(const QString &name,
                                    const QString &framePrefix,
                                    int start,
                                    int end,
                                    int numberWidth,
                                    int intervalMs,
                                    const QString &lastFrameName)
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    AnimationClip clip;
    clip.intervalMs = intervalMs;

    for (int i = start; i <= end; ++i) {
        const QString frameName =
            QString("%1%2.png")
                .arg(framePrefix)
                .arg(i, numberWidth, 10, QLatin1Char('0'));

        if (cache->contains(frameName)) {
            const QPixmap pixmap = cache->frame(frameName);

            if (!pixmap.isNull()) {
                clip.frames.append(pixmap);
            }
        } else {


            qWarning() << "AnimationManager: missing frame:"
                       << frameName
                       << "for animation:"
                       << name;
        }
    }

    if (!lastFrameName.isEmpty()) {
        if (cache->contains(lastFrameName)) {
            const QPixmap pixmap = cache->frame(lastFrameName);

            if (!pixmap.isNull()) {
                clip.frames.append(pixmap);
            }
        } else {
            qWarning() << "AnimationManager: missing last frame:"
                       << lastFrameName
                       << "for animation:"
                       << name;
        }
    }

    if (!clip.isValid()) {
        qWarning() << "AnimationManager: failed to register animation:" << name;
        return false;
    }

    m_clips.insert(name, clip);

    qDebug() << "AnimationManager: registered"
             << name
             << "frames:" << clip.frames.size()
             << "interval:" << clip.intervalMs;

    return true;
}

bool AnimationManager::addAnimationReverse(const QString &name,
                                           const QString &framePrefix,
                                           int start,
                                           int end,
                                           int numberWidth,
                                           int intervalMs,
                                           const QString &lastFrameName)
{
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    AnimationClip clip;
    clip.intervalMs = intervalMs;

    const int step = start >= end ? -1 : 1;
    for (int i = start; ; i += step) {
        const QString frameName =
            QString("%1%2.png")
                .arg(framePrefix)
                .arg(i, numberWidth, 10, QLatin1Char('0'));

        if (cache->contains(frameName)) {
            const QPixmap pixmap = cache->frame(frameName);

            if (!pixmap.isNull()) {
                clip.frames.append(pixmap);
            }
        } else {
            qWarning() << "AnimationManager: missing frame:"
                       << frameName
                       << "for animation:" << name;
        }

        if (i == end) {
            break;
        }
    }

    if (!lastFrameName.isEmpty()) {
        if (cache->contains(lastFrameName)) {
            const QPixmap pixmap = cache->frame(lastFrameName);

            if (!pixmap.isNull()) {
                clip.frames.append(pixmap);
            }
        } else {
            qWarning() << "AnimationManager: missing last frame:"
                       << lastFrameName
                       << "for animation:" << name;
        }
    }

    if (!clip.isValid()) {
        qWarning() << "AnimationManager: failed to register animation:" << name;
        return false;
    }

    m_clips.insert(name, clip);

    qDebug() << "AnimationManager: registered"
             << name
             << "frames:" << clip.frames.size()
             << "interval:" << clip.intervalMs;

    return true;
}
