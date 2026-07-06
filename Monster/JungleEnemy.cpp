#include "Monster/JungleEnemy.h"

#include <QColor>
#include <QSize>
#include <QString>

namespace
{
struct JungleEnemyConfig
{
    int hp = 200;
    qreal speed = 40.0;
    int reward = 10;
    int force = 15;
    int armor = 0;
    bool blockable = true;
    bool targetable = true;
    MonsterType monsterType = MonsterType::Canibal;
    QColor healthColor = QColor(40, 210, 70);
    QString idleFrameName = QStringLiteral("Canibal_0001.png");
    QSize fallbackSize = QSize(42, 54);
    QColor fallbackColor = QColor(70, 145, 72);
};

JungleEnemyConfig configForType(int type)
{
    switch (type) {
    case 11:
        return {200, 40.0, 10, 15, 0, true, true,
                MonsterType::Canibal, QColor(40, 210, 70),
                QStringLiteral("Canibal_0001.png"), QSize(42, 54), QColor(70, 145, 72)};
    case 12:
        return {2500, 30.0, 500, 60, 0, true, true,
                MonsterType::Gorilla, QColor(65, 205, 95),
                QStringLiteral("Gorilla_0001.png"), QSize(82, 90), QColor(105, 80, 58)};
    case 13:
        return {120, 40.0, 20, 15, 0, true, true,
                MonsterType::Hunter, QColor(40, 210, 70),
                QStringLiteral("CanibalHunter_0001.png"), QSize(44, 56), QColor(70, 130, 68)};
    case 14:
        return {480, 35.0, 50, 30, 0, true, true,
                MonsterType::Priest, QColor(65, 205, 95),
                QStringLiteral("CanibalShamanPriest_0001.png"), QSize(46, 62), QColor(80, 150, 90)};
    case 15:
        return {480, 35.0, 50, 30, 0, true, true,
                MonsterType::Shaman, QColor(65, 205, 95),
                QStringLiteral("CanibalShamanMagic_0001.png"), QSize(46, 62), QColor(90, 135, 100)};
    case 16:
        return {480, 35.0, 50, 30, 0, true, true,
                MonsterType::Shield, QColor(65, 205, 95),
                QStringLiteral("CanibalShamanShield_0001.png"), QSize(50, 64), QColor(80, 130, 80)};
    case 17:
        return {480, 35.0, 50, 30, 0, false, true,
                MonsterType::WingRider, QColor(65, 205, 95),
                QStringLiteral("CanibalWingRider_0001.png"), QSize(62, 62), QColor(95, 150, 110)};
    default:
        return {};
    }
}
}

JungleEnemy::JungleEnemy(int type,
                         const QVector<QPointF> &path,
                         QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    const JungleEnemyConfig config = configForType(type);

    setMonsterType(config.monsterType);
    setIdleFrameName(config.idleFrameName);
    setHealthBarColor(config.healthColor);
    setMonsterPixmap(createMonsterPixmap(type));
    setMonsterStats(config.hp, config.speed, config.reward, config.force);
    setArmor(config.armor);
    setCanBeBlockedBySoldier(config.blockable);
    setCanBeTargetedByTower(config.targetable);
}

QPixmap JungleEnemy::createMonsterPixmap(int type) const
{
    const JungleEnemyConfig config = configForType(type);
    return monsterPixmapFromFrame(config.idleFrameName,
                                  config.fallbackSize,
                                  config.fallbackColor);
}
