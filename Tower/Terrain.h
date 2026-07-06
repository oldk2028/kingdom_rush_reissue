#ifndef TERRAIN_H
#define TERRAIN_H

#include <QObject>
#include <QGraphicsPixmapItem>


class Terrain : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    explicit Terrain(int tag, QGraphicsItem *parent = nullptr);

    int tag() const;
    bool hasTower() const;
    void setHasTower(bool hasTower);

signals:
    void clicked(Terrain *terrain);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

private:
    QPixmap createTerrainPixmap(bool hovered) const;

private:
    int m_tag;
    bool m_hasTower;
};

#endif
