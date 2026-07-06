#ifndef BUILD_PROGRESS_ITEM_H
#define BUILD_PROGRESS_ITEM_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QElapsedTimer>
#include <QPixmap>
#include <QString>
#include <QTimer>

class BuildProgressItem : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit BuildProgressItem(const QString &constructingFrameName,
                               QGraphicsItem *parent = nullptr);

    bool isValid() const;

    void start(int durationMs);
    void stop();

private slots:
    void updateProgress();

private:
    QPixmap loadFrameOrFallback(const QString &frameName,
                                const QPixmap &fallback) const;

    QPixmap createFallbackConstructingPixmap() const;
    QPixmap createFallbackBarBackgroundPixmap() const;
    QPixmap createFallbackBarPixmap() const;

    void setupBarItems();
    void setProgress(qreal progress);

private:
    QGraphicsPixmapItem *m_barBackgroundItem;
    QGraphicsPixmapItem *m_barItem;

    QPixmap m_barFullPixmap;

    QTimer m_timer;
    QElapsedTimer m_elapsedTimer;
    int m_durationMs;
    bool m_valid;
};

#endif
