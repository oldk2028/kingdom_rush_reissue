#ifndef CHOOSE_DIFFICULTY_H
#define CHOOSE_DIFFICULTY_H

#include "Scene/SceneScreen.h"

class ChooseDifficulty : public SceneScreen
{
    Q_OBJECT

public:
    explicit ChooseDifficulty(QGraphicsScene *scene,
                              QGraphicsView *view,
                              QObject *parent = nullptr);

    void render(int level);

signals:
    void startRequested(int level, int difficulty);
    void backRequested();

private:
    struct LevelDescription
    {
        QString title = QStringLiteral("锤头要塞");
        QString modeTitle = QStringLiteral("挑战");
        QString body = QStringLiteral("崇高的战士！\n\n作为一名将军，您的国王卡德拉需要你的服务。");
    };

    LevelDescription loadLevelDescription(int level) const;
    void drawBadges(const QRectF &panelRect, qreal panelScale, int level);
};

#endif
