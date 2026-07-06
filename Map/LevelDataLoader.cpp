#include "Map/LevelDataLoader.h"

#include <QDebug>
#include <QDomDocument>
#include <QDomElement>
#include <QFile>
#include <QString>

namespace
{
QDomElement valueForKey(const QDomElement &dict, const QString &key)
{
    QDomElement element = dict.firstChildElement();

    while (!element.isNull()) {
        if (element.tagName() == QStringLiteral("key") && element.text() == key) {
            return element.nextSiblingElement();
        }
        element = element.nextSiblingElement();
    }

    return QDomElement();
}

QString stringForKey(const QDomElement &dict, const QString &key)
{
    const QDomElement value = valueForKey(dict, key);
    return value.isNull() ? QString() : value.text();
}
}

namespace LevelDataLoader
{
QVector<QVector<QVector<QPointF>>> loadPaths(int levelId)
{
    QFile file(QStringLiteral(":/Resources/level%1_paths.plist").arg(levelId));

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "LevelDataLoader: failed to open path plist" << file.fileName();
        return {};
    }

    QDomDocument document;
    QString errorMessage;
    int errorLine = 0;
    int errorColumn = 0;

    if (!document.setContent(&file, &errorMessage, &errorLine, &errorColumn)) {
        qWarning() << "LevelDataLoader: failed to parse path plist"
                   << file.fileName()
                   << errorMessage
                   << "line" << errorLine
                   << "column" << errorColumn;
        return {};
    }

    const QDomElement rootDict =
        document.documentElement().firstChildElement(QStringLiteral("dict"));
    const QDomElement pathsArray = valueForKey(rootDict, QStringLiteral("paths"));

    QVector<QVector<QVector<QPointF>>> result;

    for (QDomElement roadArray = pathsArray.firstChildElement(QStringLiteral("array"));
         !roadArray.isNull();
         roadArray = roadArray.nextSiblingElement(QStringLiteral("array"))) {
        QVector<QVector<QPointF>> roadPaths;

        for (QDomElement pathArray = roadArray.firstChildElement(QStringLiteral("array"));
             !pathArray.isNull();
             pathArray = pathArray.nextSiblingElement(QStringLiteral("array"))) {
            QVector<QPointF> path;

            for (QDomElement pointDict = pathArray.firstChildElement(QStringLiteral("dict"));
                 !pointDict.isNull();
                 pointDict = pointDict.nextSiblingElement(QStringLiteral("dict"))) {
                bool okX = false;
                bool okY = false;
                const qreal x = stringForKey(pointDict, QStringLiteral("x")).toDouble(&okX);
                const qreal y = stringForKey(pointDict, QStringLiteral("y")).toDouble(&okY);

                if (okX && okY) {



                    path.push_back(QPointF(x * 1.15, y * 1.20 + 50.0));
                }
            }

            roadPaths.push_back(path);
        }

        result.push_back(roadPaths);
    }

    return result;
}

QVector<QPointF> loadPath(int levelId, int roadIndex, int pathIndex)
{
    const QVector<QVector<QVector<QPointF>>> paths = loadPaths(levelId);

    if (roadIndex >= 0 && roadIndex < paths.size()) {
        const QVector<QVector<QPointF>> &roadPaths = paths.at(roadIndex);

        if (pathIndex >= 0 && pathIndex < roadPaths.size()) {
            return roadPaths.at(pathIndex);
        }
    }

    return {};
}
}
