#include "Data/SpriteFrameCache.h"

#include <QDebug>
#include <QDomDocument>
#include <QDomElement>
#include <QFile>
#include <QPainter>
#include <QStringList>
#include <QRegularExpression>
#include <QTransform>

SpriteFrameCache *SpriteFrameCache::instance()
{
    static SpriteFrameCache cache;
    return &cache;
}

bool SpriteFrameCache::load(const QString &plistPath, const QString &texturePath)
{


    if (m_loadedSpriteSheets.contains(plistPath)) {
        return true;
    }

    QFile plistFile(plistPath);
    if (!plistFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "SpriteFrameCache: failed to open plist:" << plistPath;
        return false;
    }

    QDomDocument document;
    QString errorMessage;
    int errorLine = 0;
    int errorColumn = 0;

    if (!document.setContent(&plistFile, &errorMessage, &errorLine, &errorColumn)) {
        qWarning() << "SpriteFrameCache: failed to parse plist:"
                   << errorMessage
                   << "line:" << errorLine
                   << "column:" << errorColumn;
        return false;
    }

    QPixmap texture;
    if (!texture.load(texturePath)) {
        qWarning() << "SpriteFrameCache: failed to load texture:" << texturePath;
        return false;
    }

    const QString textureKey = texturePath;
    m_textures.insert(textureKey, texture);

    const QDomElement plistElement = document.documentElement();
    const QDomElement rootDict = plistElement.firstChildElement("dict");

    if (rootDict.isNull()) {
        qWarning() << "SpriteFrameCache: root dict missing.";
        return false;
    }

    const QDomElement framesDict = valueForKey(rootDict, "frames");

    if (framesDict.isNull()) {
        qWarning() << "SpriteFrameCache: frames dict missing.";
        return false;
    }

    QHash<QString, QString> aliasToFrame;
    int loadedCount = 0;

    QDomElement keyElement = framesDict.firstChildElement();

    while (!keyElement.isNull()) {
        if (keyElement.tagName() != "key") {
            keyElement = keyElement.nextSiblingElement();
            continue;
        }

        const QString frameName = keyElement.text();
        const QDomElement frameDict = keyElement.nextSiblingElement("dict");

        if (!frameDict.isNull()) {
            FrameData data;
            data.textureKey = textureKey;

            QString rectText = stringForKey(frameDict, "textureRect");
            if (rectText.isEmpty()) {
                rectText = stringForKey(frameDict, "frame");
            }

            data.textureRect = parseRectString(rectText);

            const QString spriteSizeText = stringForKey(frameDict, "spriteSize");
            if (!spriteSizeText.isEmpty()) {
                data.spriteSize = parseSizeString(spriteSizeText);
            }

            QString sourceSizeText = stringForKey(frameDict, "spriteSourceSize");
            if (sourceSizeText.isEmpty()) {
                sourceSizeText = stringForKey(frameDict, "sourceSize");
            }

            if (!sourceSizeText.isEmpty()) {
                data.sourceSize = parseSizeString(sourceSizeText);
            }

            const QString offsetText = stringForKey(frameDict, "spriteOffset");
            if (!offsetText.isEmpty()) {
                data.offset = parsePointString(offsetText);
            }

            data.rotated = boolForKey(frameDict, "textureRotated");

            if (!data.textureRect.isEmpty()) {
                if (!data.spriteSize.isValid() || data.spriteSize.isEmpty()) {
                    data.spriteSize = data.rotated
                                          ? QSize(data.textureRect.height(), data.textureRect.width())
                                          : data.textureRect.size();
                }

                if (!data.sourceSize.isValid() || data.sourceSize.isEmpty()) {
                    data.sourceSize = data.spriteSize;
                }

                m_frames.insert(frameName, data);
                m_pixmapCache.remove(frameName);
                ++loadedCount;

                const QDomElement aliasesElement = valueForKey(frameDict, "aliases");
                if (!aliasesElement.isNull() && aliasesElement.tagName() == "array") {
                    QDomElement aliasElement = aliasesElement.firstChildElement("string");

                    while (!aliasElement.isNull()) {
                        aliasToFrame.insert(aliasElement.text(), frameName);
                        aliasElement = aliasElement.nextSiblingElement("string");
                    }
                }
            }
        }

        if (frameDict.isNull()) {
            keyElement = keyElement.nextSiblingElement();
        } else {
            keyElement = frameDict.nextSiblingElement();
        }
    }

    for (auto it = aliasToFrame.constBegin(); it != aliasToFrame.constEnd(); ++it) {
        if (m_frames.contains(it.value())) {
            m_frames.insert(it.key(), m_frames.value(it.value()));
            m_pixmapCache.remove(it.key());
        }
    }

    if (loadedCount > 0) {
        m_loadedSpriteSheets.insert(plistPath);
    }

    qDebug() << "SpriteFrameCache: loaded" << loadedCount
             << "frames from" << plistPath
             << "total frames:" << m_frames.size();

    return loadedCount > 0;
}

bool SpriteFrameCache::contains(const QString &frameName) const
{
    return m_frames.contains(frameName);
}

QPixmap SpriteFrameCache::frame(const QString &frameName) const
{
    auto cached = m_pixmapCache.constFind(frameName);
    if (cached != m_pixmapCache.constEnd()) {
        return cached.value();
    }

    if (!m_frames.contains(frameName)) {
        qWarning() << "SpriteFrameCache: missing frame:" << frameName;
        return QPixmap();
    }

    const QPixmap pixmap = makePixmap(m_frames.value(frameName));
    if (!pixmap.isNull()) {
        m_pixmapCache.insert(frameName, pixmap);
    }

    return pixmap;
}

int SpriteFrameCache::warmUp(const QStringList &frameNames) const
{
    int warmed = 0;

    for (const QString &frameName : frameNames) {
        if (frameName.isEmpty() || !m_frames.contains(frameName)) {
            continue;
        }

        if (!frame(frameName).isNull()) {
            ++warmed;
        }
    }

    return warmed;
}

QStringList SpriteFrameCache::frameNames() const
{
    return m_frames.keys();
}

void SpriteFrameCache::clear()
{
    m_textures.clear();
    m_frames.clear();
    m_pixmapCache.clear();
    m_loadedSpriteSheets.clear();
}

QPixmap SpriteFrameCache::makePixmap(const FrameData &data) const
{
    if (!m_textures.contains(data.textureKey)) {
        qWarning() << "SpriteFrameCache: missing texture for frame.";
        return QPixmap();
    }

    QPixmap piece = m_textures.value(data.textureKey).copy(data.textureRect);

    if (data.rotated) {
        QTransform transform;
        transform.rotate(-90);
        piece = piece.transformed(transform, Qt::SmoothTransformation);
    }

    if (!data.sourceSize.isValid() ||
        data.sourceSize.isEmpty() ||
        data.sourceSize == piece.size()) {
        return piece;
    }

    QPixmap result(data.sourceSize);
    result.fill(Qt::transparent);

    QPainter painter(&result);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);

    const qreal x = (data.sourceSize.width() - piece.width()) / 2.0 + data.offset.x();
    const qreal y = (data.sourceSize.height() - piece.height()) / 2.0 - data.offset.y();

    painter.drawPixmap(QPointF(x, y), piece);

    return result;
}

QDomElement SpriteFrameCache::valueForKey(const QDomElement &dict, const QString &key) const
{
    QDomElement element = dict.firstChildElement();

    while (!element.isNull()) {
        if (element.tagName() == "key" && element.text() == key) {
            return element.nextSiblingElement();
        }

        element = element.nextSiblingElement();
    }

    return QDomElement();
}

QString SpriteFrameCache::stringForKey(const QDomElement &dict, const QString &key) const
{
    const QDomElement value = valueForKey(dict, key);

    if (value.isNull()) {
        return QString();
    }

    return value.text();
}

bool SpriteFrameCache::boolForKey(const QDomElement &dict, const QString &key) const
{
    const QDomElement value = valueForKey(dict, key);

    if (value.isNull()) {
        return false;
    }

    if (value.tagName() == "true") {
        return true;
    }

    if (value.tagName() == "false") {
        return false;
    }

    const QString text = value.text().trimmed().toLower();
    return text == "true" || text == "1";
}

QRect SpriteFrameCache::parseRectString(const QString &text) const
{
    QRegularExpression re("-?\\d+(?:\\.\\d+)?");
    QRegularExpressionMatchIterator it = re.globalMatch(text);

    QList<qreal> numbers;

    while (it.hasNext()) {
        numbers.append(it.next().captured(0).toDouble());
    }

    if (numbers.size() < 4) {
        return QRect();
    }

    return QRect(qRound(numbers[0]),
                 qRound(numbers[1]),
                 qRound(numbers[2]),
                 qRound(numbers[3]));
}

QSize SpriteFrameCache::parseSizeString(const QString &text) const
{
    QRegularExpression re("-?\\d+(?:\\.\\d+)?");
    QRegularExpressionMatchIterator it = re.globalMatch(text);

    QList<qreal> numbers;

    while (it.hasNext()) {
        numbers.append(it.next().captured(0).toDouble());
    }

    if (numbers.size() < 2) {
        return QSize();
    }

    return QSize(qRound(numbers[0]), qRound(numbers[1]));
}

QPointF SpriteFrameCache::parsePointString(const QString &text) const
{
    QRegularExpression re("-?\\d+(?:\\.\\d+)?");
    QRegularExpressionMatchIterator it = re.globalMatch(text);

    QList<qreal> numbers;

    while (it.hasNext()) {
        numbers.append(it.next().captured(0).toDouble());
    }

    if (numbers.size() < 2) {
        return QPointF(0.0, 0.0);
    }

    return QPointF(numbers[0], numbers[1]);
}
