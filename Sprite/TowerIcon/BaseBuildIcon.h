#ifndef BASE_BUILD_ICON_H
#define BASE_BUILD_ICON_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>

class BaseBuildIcon : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    enum BuildType
    {
        Archer = 1,
        Barracks = 2,
        Mage = 3,
        Artillery = 4,
        Update = 5,
        Sell = 100,
        Rally = 101
    };

public:
    explicit BaseBuildIcon(int type, int money, QGraphicsItem *parent = nullptr);

    int type() const;
    int money() const;
    bool isAble() const;
    bool isSelected() const;

    void setSelected();
    void setNotSelected();
    void refreshByGold(int gold);
    void setPriceVisible(bool visible);

signals:
    void clicked(BaseBuildIcon *icon);
    void hovered(BaseBuildIcon *icon);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;

private:
    QString baseFrameName(bool disabled) const;
    QString priceTagFrameName(bool disabled) const;
    QString checkFrameName(bool disabled) const;

    QPixmap createBasePixmap() const;
    QPixmap createPriceTagPixmap() const;
    QPixmap createCheckPixmap() const;

    QPixmap createFallbackBasePixmap() const;
    QPixmap createFallbackPriceTagPixmap() const;
    QPixmap createFallbackCheckPixmap() const;

    void updateVisual();
    void updatePriceTextPosition();

private:
    int m_type;
    int m_money;
    bool m_isAble;
    bool m_isSelected;

    QGraphicsPixmapItem *m_priceTagItem;
    QGraphicsTextItem *m_priceText;
    QGraphicsPixmapItem *m_checkItem;
};

#endif
