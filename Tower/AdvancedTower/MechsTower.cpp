#include "Tower/AdvancedTower/MechsTower.h"

#include "Monster/BaseMonster.h"
#include "Soldier/Mecha.h"
#include "Tower/AdvancedTower/AdvancedTowerVisuals.h"
#include "Tower/Terrain.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QList>
#include <QPointer>
#include <QTimer>
#include <QVariantAnimation>

using namespace AdvancedTowerVisuals;

MechsTower::MechsTower(QGraphicsItem *parent)
    : BaseTower(parent),
      m_layer3(nullptr),
      m_layer4(nullptr),
      m_layer6(nullptr),
      m_layer7(nullptr),
      m_layer8(nullptr),
      m_layer9(nullptr),
      m_layer3Timer(nullptr),
      m_layer4Timer(nullptr),
      m_layer6Timer(nullptr),
      m_layer7Timer(nullptr),
      m_layer8Timer(nullptr),
      m_layer9Timer(nullptr),
      m_revealAnimation(nullptr),
      m_mecha(nullptr),
      m_mechaRallyPoint(0.0, 40.0)
{
    setTowerStats(TowerType::MechsTower, 5, 0, 200.0, 550, 0, 0.0);

    QPixmap transparent(132, 148);
    transparent.fill(Qt::transparent);
    setPixmap(transparent);
    setOffset(-transparent.width() / 2.0, -transparent.height() / 2.0);
    setTransformationMode(Qt::SmoothTransformation);
    setShapeMode(QGraphicsPixmapItem::BoundingRectShape);

    createLayer(this, "tower_mechs_layer1_0001.png", QSize(132, 148), QColor(95, 115, 120), "M1", 1);
    m_layer3 = createLayer(this, "tower_mechs_layer3_0001.png", QSize(132, 148), QColor(95, 115, 120), "M3", 3);
    m_layer4 = createLayer(this, "tower_mechs_layer4_0001.png", QSize(132, 148), QColor(95, 115, 120), "M4", 4);
    createLayer(this, "tower_mechs_layer5_0001.png", QSize(132, 148), QColor(95, 115, 120), "M5", 5);
    m_layer6 = createLayer(this, "tower_mechs_layer6_0001.png", QSize(132, 148), QColor(95, 115, 120), "M6", 6);
    m_layer7 = createLayer(this, "tower_mechs_layer7_0001.png", QSize(132, 148), QColor(95, 115, 120), "M7", 7);
    m_layer8 = createLayer(this, "tower_mechs_layer8_0001.png", QSize(132, 148), QColor(95, 115, 120), "M8", 8);
    m_layer9 = createLayer(this, "tower_mechs_layer9_0001.png", QSize(132, 148), QColor(95, 115, 120), "M9", 9);
}

MechsTower::~MechsTower()
{
    stopTimer(m_layer3Timer);
    stopTimer(m_layer4Timer);
    stopTimer(m_layer6Timer);
    stopTimer(m_layer7Timer);
    stopTimer(m_layer8Timer);
    stopTimer(m_layer9Timer);

    if (m_revealAnimation) {
        m_revealAnimation->stop();
        m_revealAnimation->deleteLater();
        m_revealAnimation = nullptr;
    }

    removeMecha();
}

void MechsTower::activateImmediately()
{
    BaseTower::activateImmediately();
    stopAttackTimer();
    playBuildAnimation();

    QTimer::singleShot(1000, this, [this]() {
        createMecha();
    });
}

void MechsTower::removeTower()
{
    stopTimer(m_layer3Timer);
    stopTimer(m_layer4Timer);
    stopTimer(m_layer6Timer);
    stopTimer(m_layer7Timer);
    stopTimer(m_layer8Timer);
    stopTimer(m_layer9Timer);

    if (m_revealAnimation) {
        m_revealAnimation->stop();
        m_revealAnimation->deleteLater();
        m_revealAnimation = nullptr;
    }

    removeMecha();
    BaseTower::removeTower();
}

void MechsTower::setPaused(bool paused)
{
    if (isPaused() == paused) {
        return;
    }

    if (paused) {
        stopTimer(m_layer3Timer);
        stopTimer(m_layer4Timer);
        stopTimer(m_layer6Timer);
        stopTimer(m_layer7Timer);
        stopTimer(m_layer8Timer);
        stopTimer(m_layer9Timer);
        if (m_revealAnimation) {
            m_revealAnimation->pause();
        }
    }

    BaseTower::setPaused(paused);
    stopAttackTimer();

    if (m_mecha) {
        m_mecha->setPaused(paused);
    }

    if (!paused && m_revealAnimation) {
        m_revealAnimation->resume();
    }
}

void MechsTower::setRallyPoint(const QPointF &scenePoint)
{
    m_mechaRallyPoint = scenePoint - towerSceneCenter();

    if (m_mecha) {
        m_mecha->runToLocation(scenePoint);
    }
}

bool MechsTower::canAttackMonster(BaseMonster *monster) const
{
    Q_UNUSED(monster);
    return false;
}

void MechsTower::attackMonster(BaseMonster *monster)
{
    Q_UNUSED(monster);
}

void MechsTower::playBuildAnimation()
{
    if (m_revealAnimation) {
        m_revealAnimation->stop();
        m_revealAnimation->deleteLater();
        m_revealAnimation = nullptr;
    }

    applyCenteredFrame(m_layer9,
                       frameOrFallback("tower_mechs_layer9_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M9"));
    m_layer9->setVisible(true);

    const QList<QGraphicsPixmapItem *> revealLayers = {
        m_layer3,
        m_layer4,
        m_layer6,
        m_layer7,
        m_layer8,
        m_layer9
    };

    for (QGraphicsPixmapItem *layer : revealLayers) {
        if (!layer) {
            continue;
        }

        layer->setOpacity(0.0);
        layer->setScale(0.65);
    }

    playOnce(this, m_layer3, m_layer3Timer, "MechsTower_layer3");
    playOnce(this, m_layer4, m_layer4Timer, "MechsTower_layer4");
    playOnce(this, m_layer6, m_layer6Timer, "MechsTower_layer6");
    playOnce(this, m_layer7, m_layer7Timer, "MechsTower_layer7");
    playOnce(this, m_layer8, m_layer8Timer, "MechsTower_layer8");
    playOnce(this, m_layer9, m_layer9Timer, "MechsTower_layer9", "tower_mechs_layer9_0023.png");

    QVariantAnimation *revealAnimation = new QVariantAnimation(this);
    revealAnimation->setDuration(1400);
    revealAnimation->setStartValue(0.0);
    revealAnimation->setEndValue(1.0);
    m_revealAnimation = revealAnimation;

    QObject::connect(revealAnimation, &QVariantAnimation::valueChanged,
                     this,
                     [revealLayers](const QVariant &value) {
                         const qreal progress = value.toReal();
                         const qreal scale = 0.65 + progress * 0.35;

                         for (QGraphicsPixmapItem *layer : revealLayers) {
                             if (!layer) {
                                 continue;
                             }

                             layer->setOpacity(progress);
                             layer->setScale(scale);
                         }
                     });

    QObject::connect(revealAnimation, &QVariantAnimation::finished,
                     this,
                     [this, revealLayers, revealAnimation]() {
                         for (QGraphicsPixmapItem *layer : revealLayers) {
                             if (!layer) {
                                 continue;
                             }

                             layer->setOpacity(1.0);
                             layer->setScale(1.0);
                         }

                         if (m_revealAnimation == revealAnimation) {
                             m_revealAnimation = nullptr;
                         }

                         revealAnimation->deleteLater();
                     });

    revealAnimation->start();

    QTimer::singleShot(2200, this, [this]() {
        playOnce(this, m_layer3, m_layer3Timer, "MechsTower_layer3_r", "tower_mechs_layer3_0001.png");
        playOnce(this, m_layer4, m_layer4Timer, "MechsTower_layer4_r", "tower_mechs_layer4_0001.png");
    });

    QTimer::singleShot(3400, this, [this]() {
        resetLayersToIdle();
    });
}

void MechsTower::resetLayersToIdle()
{
    applyCenteredFrame(m_layer3,
                       frameOrFallback("tower_mechs_layer3_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M3"));
    applyCenteredFrame(m_layer4,
                       frameOrFallback("tower_mechs_layer4_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M4"));
    applyCenteredFrame(m_layer6,
                       frameOrFallback("tower_mechs_layer6_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M6"));
    applyCenteredFrame(m_layer7,
                       frameOrFallback("tower_mechs_layer7_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M7"));
    applyCenteredFrame(m_layer8,
                       frameOrFallback("tower_mechs_layer8_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M8"));
    applyCenteredFrame(m_layer9,
                       frameOrFallback("tower_mechs_layer9_0001.png",
                                       QSize(132, 148),
                                       QColor(95, 115, 120),
                                       "M9"));
    if (m_layer9) {
        m_layer9->setVisible(false);
    }
}

void MechsTower::createMecha()
{
    if (!scene() || m_mecha) {
        return;
    }

    Mecha *mecha = new Mecha(towerSceneCenter());
    const QPointF startPoint = towerSceneCenter() + m_mechaRallyPoint;
    mecha->setPos(startPoint);
    mecha->setZValue(startPoint.y() / 10.0 + 70.0);
    scene()->addItem(mecha);

    if (isPaused()) {
        mecha->setPaused(true);
    } else {
        mecha->start();
    }

    m_mecha = mecha;
}

void MechsTower::removeMecha()
{
    if (!m_mecha) {
        return;
    }

    Mecha *mecha = m_mecha.data();
    m_mecha = nullptr;

    if (mecha) {
        mecha->removeMecha();
    }
}

QPointF MechsTower::towerSceneCenter() const
{
    return terrain() ? terrain()->pos() : sceneBoundingRect().center();
}
