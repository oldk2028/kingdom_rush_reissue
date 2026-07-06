#include "Scene/ChooseDifficulty.h"

#include "Data/SaveManager.h"
#include "Data/SoundManager.h"
#include "Scene/SceneLayout.h"

#include <QColor>
#include <QDomDocument>
#include <QDomElement>
#include <QFile>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QPointF>
#include <QtGlobal>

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

ChooseDifficulty::ChooseDifficulty(QGraphicsScene *scene,
                                   QGraphicsView *view,
                                   QObject *parent)
    : SceneScreen(scene, view, parent)
{
}

void ChooseDifficulty::render(int level)
{
    clearScene();
    ensureCommonUiSpriteSheetsLoaded();
    SoundManager::playGameTheme1();

    if (!m_scene) {
        return;
    }


    fillWithTiledFrame(QStringLiteral("encyclopedia_bgTile.png"), QSizeF(320.0, 160.0), 0);

    const QRectF panelRect = KR::levelSelectPanelRect();
    const qreal panelScale = KR::levelSelectPanelScale(panelRect);

    addFrameSprite(QStringLiteral("LevelSelect_Bg.png"),
                   panelRect,
                   1,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    const QString thumbFrame = QStringLiteral("thumb_stage%1.png").arg(level + 1);
    addFrameSprite(thumbFrame,
                   KR::levelSelectReferenceRect(panelRect, 496.0, 444.0, 260.0, 400.0),
                   2,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addFrameSprite(QStringLiteral("LevelSelect_loupe.png"),
                   KR::levelSelectReferenceRect(panelRect, 536.0, 484.0, KR::LevelSelectNativeWidth * 0.21, 390.0),
                   3,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    drawBadges(panelRect, panelScale, level);

    const LevelDescription description = loadLevelDescription(level);
    const qreal textLeft = panelRect.left() + 568.0 * panelScale;

    QGraphicsTextItem *title = addWrappedText(description.title,
                                              QRectF(textLeft,
                                                     panelRect.top() + 16.0 * panelScale,
                                                     410.0 * panelScale,
                                                     52.0 * panelScale),
                                              34,
                                              QColor(24, 20, 16),
                                              true,
                                              5);
    if (title) {
        title->setRotation(3.0);
    }

    QGraphicsTextItem *modeTitle = addWrappedText(description.modeTitle,
                                                  QRectF(textLeft,
                                                         panelRect.top() + 70.0 * panelScale,
                                                         390.0 * panelScale,
                                                         42.0 * panelScale),
                                                  25,
                                                  QColor(65, 94, 241),
                                                  true,
                                                  5);
    if (modeTitle) {
        modeTitle->setRotation(3.0);
    }

    QGraphicsTextItem *body = addWrappedText(description.body,
                                             QRectF(textLeft,
                                                    panelRect.top() + 116.0 * panelScale,
                                                    455.0 * panelScale,
                                                    292.0 * panelScale),
                                             19,
                                             QColor(28, 24, 20),
                                             false,
                                             5);
    if (body) {
        body->setRotation(3.0);
    }

    const QRectF startRect = KR::levelSelectReferenceRect(panelRect, 164.0, 164.0,
                                                    KR::LevelSelectNativeWidth * 0.8,
                                                    100.0);
    addFrameSprite(QStringLiteral("levelSelect_startMode_0001.png"),
                   startRect,
                   6,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addButton(QString(),
              startRect.adjusted(-12.0, -12.0, 12.0, 12.0),
              [this, level]() {
                  emit startRequested(level, 0);
              },
              ButtonVisual::Transparent,
              20);

    const QRectF backRect = KR::levelSelectReferenceRect(panelRect, 100.0, 100.0,
                                                   KR::LevelSelectNativeWidth * 0.87,
                                                   580.0);
    addFrameSprite(QStringLiteral("LevelSelect_Back_0001.png"),
                   backRect,
                   6,
                   1.0,
                   true,
                   Qt::KeepAspectRatio);

    addButton(QString(),
              backRect.adjusted(-10.0, -10.0, 10.0, 10.0),
              [this]() {
                  emit backRequested();
              },
              ButtonVisual::Transparent,
              20);
}

ChooseDifficulty::LevelDescription ChooseDifficulty::loadLevelDescription(int level) const
{
    LevelDescription description;
    QFile file(QStringLiteral(":/Resources/level%1_description.xml").arg(level));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return description;
    }

    QDomDocument document;
    if (!document.setContent(&file)) {
        return description;
    }

    const QDomElement array = document.documentElement().firstChildElement(QStringLiteral("array"));
    const QDomElement dict = array.firstChildElement(QStringLiteral("dict"));
    if (dict.isNull()) {
        return description;
    }

    const QString title = stringForKey(dict, QStringLiteral("blueStrTop"));
    const QString modeTitle = stringForKey(dict, QStringLiteral("blueStr1"));
    const QString body = stringForKey(dict, QStringLiteral("blackStr1"));

    if (!title.isEmpty()) {
        description.title = title;
    }
    if (!modeTitle.isEmpty()) {
        description.modeTitle = modeTitle;
    }
    if (!body.isEmpty()) {
        description.body = body;
    }
    return description;
}

void ChooseDifficulty::drawBadges(const QRectF &panelRect, qreal panelScale, int level)
{
    const int slot = SaveManager::instance()->currentSlot();
    const int starCount = qMin(SaveManager::instance()->levelStars(slot, level), 3);

    struct BadgeLayout
    {
        qreal x;
        qreal y;
        qreal rotation;
        QString emptyFrame;
        QString filledFrame;
        bool canFill;
    };

    const BadgeLayout badges[] = {
        {210.0, 580.0, -30.0, QStringLiteral("levelSelect_badges_0002.png"), QStringLiteral("levelSelect_badges_0001.png"), true},
        {260.0, 600.0, -15.0, QStringLiteral("levelSelect_badges_0002.png"), QStringLiteral("levelSelect_badges_0001.png"), true},
        {310.0, 605.0, 0.0, QStringLiteral("levelSelect_badges_0002.png"), QStringLiteral("levelSelect_badges_0001.png"), true},
        {360.0, 600.0, 15.0, QStringLiteral("levelSelect_badges_0004.png"), QStringLiteral("levelSelect_badges_0003.png"), false},
        {410.0, 580.0, 30.0, QStringLiteral("levelSelect_badges_0006.png"), QStringLiteral("levelSelect_badges_0005.png"), false}
    };

    for (int i = 0; i < 5; ++i) {
        const bool filled = badges[i].canFill && i < starCount;
        const QPointF center(panelRect.left() + badges[i].x * panelScale,
                             panelRect.top() + (KR::LevelSelectNativeHeight - badges[i].y) * panelScale);
        QGraphicsPixmapItem *badge = addFrameSprite(filled ? badges[i].filledFrame : badges[i].emptyFrame,
                                                    KR::centeredRect(40.0 * panelScale,
                                                                     40.0 * panelScale,
                                                                     center.x(), center.y()),
                                                    5,
                                                    1.0,
                                                    true,
                                                    Qt::KeepAspectRatio);
        if (badge) {
            badge->setTransformOriginPoint(badge->boundingRect().center());
            badge->setRotation(badges[i].rotation);
        }
    }
}
