#ifndef MECHA_H
#define MECHA_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QElapsedTimer>
#include <QPointer>
#include <QTimer>
#include <QVector>

class BaseMonster;
class QTimer;

class Mecha : public QObject, public QGraphicsPixmapItem
{
public:
    explicit Mecha(const QPointF &towerSceneCenter,
                   QGraphicsItem *parent = nullptr);
    ~Mecha() override;

    void start();
    void runToLocation(const QPointF &scenePoint);
    void setPaused(bool paused);
    bool isPaused() const;
    void removeMecha();

private:
    void actionTick();
    void throwBombAt(BaseMonster *monster);
    void shootMissileAt(BaseMonster *monster);
    void dropOil();

    BaseMonster *nearestGroundMonster(int *nearbyCount = nullptr) const;
    BaseMonster *farMonster() const;

    void startActionTimer();
    void stopActionTimer();

    void beginMove(const QPointF &scenePoint);
    void moveStep();
    void updateSceneZ();

    void playBodyAnimation(const QString &animationName,
                           bool loop,
                           const QString &idleFrameName = QStringLiteral("Mecha_0001.png"));
    void playOilAnimation();
    void stopBodyAnimation();
    void stopOilAnimation();
    void applyBodyFrame(const QPixmap &pixmap);
    void applyOilFrame(const QPixmap &pixmap);
    QPixmap frameOrFallback(const QString &frameName,
                            const QSize &size,
                            const QColor &color,
                            const QString &label) const;
    QPixmap fallbackPixmap(const QSize &size,
                           const QColor &color,
                           const QString &label) const;
    void setFacingRight(bool facingRight);

private:
    QPointF m_towerSceneCenter;
    QPointF m_destination;
    bool m_paused;
    bool m_moving;
    bool m_facingRight;
    bool m_canDropOil;

    QGraphicsPixmapItem *m_body;
    QGraphicsPixmapItem *m_oilLayer;

    QTimer m_actionTimer;
    QTimer m_moveTimer;
    QTimer m_oilCooldownTimer;
    QPointer<QTimer> m_bodyAnimationTimer;
    QPointer<QTimer> m_oilAnimationTimer;

    bool m_actionTimerWasActiveBeforePause;
    bool m_moveTimerWasActiveBeforePause;
    bool m_oilCooldownTimerWasActiveBeforePause;
    bool m_bodyAnimationTimerWasActiveBeforePause;
    bool m_oilAnimationTimerWasActiveBeforePause;
};

#endif
