#include "Monster/DesertEnemy.h"

#include "Data/SpriteFrameCache.h"

#include <QBrush>
#include <QColor>
#include <QPainter>
#include <QPen>

namespace
{
struct EnemyConfig
{
    int hp = 35;
    qreal speed = 40.0;
    int reward = 10;
    int force = 8;
    int armor = 0;
    bool blockable = true;
    MonsterType monsterType = MonsterType::Thug;
    QColor healthColor = QColor(40, 210, 70);
    QString frameName = QStringLiteral("desertThug_0001.png");
};

EnemyConfig configForType(int type)
{



    switch (type) {
    case 0:
        return {35, 40.0, 10, 8, 0, true,
                MonsterType::Thug, QColor(40, 210, 70), QStringLiteral("desertThug_0001.png")};
    case 1:
        return {160, 40.0, 30, 8, 10, true,
                MonsterType::Raider, QColor(40, 210, 70), QStringLiteral("desertRaider_0001.png")};
    case 2:
        return {35, 100.0, 20, 2, 0, true,
                MonsterType::Wolf, QColor(40, 210, 70), QStringLiteral("desertWolf_0001.png")};
    case 3:
        return {290, 40.0, 100, 30, 10, true,
                MonsterType::Immortal, QColor(65, 205, 95), QStringLiteral("desertImmortal_0001.png")};
    case 4:
        return {100, 30.0, 30, 8, 0, true,
                MonsterType::Fallen, QColor(40, 210, 70), QStringLiteral("fallen_0001.png")};
    case 5:
        return {70, 50.0, 30, 0, 10, false,
                MonsterType::WaspHornet, QColor(40, 210, 70), QStringLiteral("wasp_hornet_0001.png")};
    case 7:
        return {400, 40.0, 100, 20, 20, true,
                MonsterType::Scorpion, QColor(65, 205, 95), QStringLiteral("scorpion_0001.png")};
    case 10:
        return {4000, 15.0, 800, 8, 20, true,
                MonsterType::Executioner, QColor(40, 210, 70), QStringLiteral("desertExecutioner_0001.png")};
    default:
        return {};
    }
}
}

DesertEnemy::DesertEnemy(int type,
                         const QVector<QPointF> &path,
                         QGraphicsItem *parent)
    : BaseMonster(path, parent)
{
    const EnemyConfig config = configForType(type);
    SpriteFrameCache *cache = SpriteFrameCache::instance();

    setMonsterType(config.monsterType);
    setIdleFrameName(config.frameName);
    setArmor(config.armor);
    setHealthBarColor(config.healthColor);

    if (cache && cache->contains(config.frameName)) {
        setMonsterPixmap(cache->frame(config.frameName));
    } else {
        setMonsterPixmap(createFallbackPixmap(type));
    }

    setMonsterStats(config.hp, config.speed, config.reward, config.force);
    setCanBeBlockedBySoldier(config.blockable);
}

QPixmap DesertEnemy::createFallbackPixmap(int type) const
{
    QPixmap pixmap(44, 52);
    pixmap.fill(Qt::transparent);

    QColor body(125, 82, 48);
    QColor outline(50, 32, 20);

    switch (type) {
    case 1:
        body = QColor(150, 105, 58);
        break;
    case 2:
        body = QColor(95, 74, 56);
        break;
    case 3:
        body = QColor(130, 120, 90);
        break;
    case 4:
        body = QColor(94, 94, 72);
        break;
    case 5:
        body = QColor(176, 134, 42);
        break;
    default:
        break;
    }

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(outline, 2));
    painter.setBrush(QBrush(body));
    painter.drawEllipse(QRectF(10, 4, 24, 20));
    painter.drawRoundedRect(QRectF(8, 24, 28, 22), 6, 6);

    painter.setPen(QPen(QColor(250, 230, 190), 2));
    painter.drawPoint(QPointF(17, 13));
    painter.drawPoint(QPointF(27, 13));

    return pixmap;
}
