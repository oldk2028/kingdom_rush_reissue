#ifndef SPRITE_FRAME_CACHE_H
#define SPRITE_FRAME_CACHE_H

#include <QHash>
#include <QPixmap>
#include <QPointF>
#include <QRect>
#include <QSize>
#include <QSet>
#include <QString>
#include <QStringList>

class QDomElement;

class SpriteFrameCache
{
public:
    static SpriteFrameCache *instance();

    bool load(const QString &plistPath, const QString &texturePath);
    bool contains(const QString &frameName) const;
    QPixmap frame(const QString &frameName) const;
    int warmUp(const QStringList &frameNames) const;
    QStringList frameNames() const;
    void clear();

private:
    SpriteFrameCache() = default;

private:
    struct FrameData
    {
        QRect textureRect;
        QSize spriteSize;
        QSize sourceSize;
        QPointF offset;
        bool rotated = false;
        QString textureKey;
    };

private:
    QPixmap makePixmap(const FrameData &data) const;

    QDomElement valueForKey(const QDomElement &dict, const QString &key) const;
    QString stringForKey(const QDomElement &dict, const QString &key) const;
    bool boolForKey(const QDomElement &dict, const QString &key) const;

    QRect parseRectString(const QString &text) const;
    QSize parseSizeString(const QString &text) const;
    QPointF parsePointString(const QString &text) const;

private:
    QHash<QString, QPixmap> m_textures;
    QHash<QString, FrameData> m_frames;
    mutable QHash<QString, QPixmap> m_pixmapCache;
    QSet<QString> m_loadedSpriteSheets;
};

#endif
