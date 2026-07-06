#ifndef WAVE_FLAG_H
#define WAVE_FLAG_H

#include <QGraphicsObject>
#include <QElapsedTimer>
#include <QPixmap>
#include <QTimer>

class QGraphicsSceneMouseEvent;
class QPainter;
class QStyleOptionGraphicsItem;
class QWidget;

class WaveFlag : public QGraphicsObject
{
    Q_OBJECT

public:
    explicit WaveFlag(QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget = nullptr) override;

    qreal wavePercentage() const;
    bool isShown() const;
    bool isSelected() const;

    void restartWaveFlag();
    void stopRespiration();
    void resetAfterWaveStarted();
    void setWavePercentage(qreal percentage);
    void setSelected(bool selected);
    void setPaused(bool paused);

signals:
    void clicked(WaveFlag *flag);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private slots:
    void advanceRespiration();

private:
    void loadPixmaps();
    QRectF pixmapRect(const QPixmap &pixmap) const;

private:
    QPixmap m_progressPixmap;
    QPixmap m_flagPixmap;
    QPixmap m_selectedPixmap;
    QRectF m_bounds;
    QTimer m_timer;
    qreal m_percentage;
    bool m_isShown;
    bool m_selected;
    bool m_paused;
    bool m_timerWasActiveBeforePause;
    QElapsedTimer m_animationClock;
    int m_progressStep;
};

#endif
