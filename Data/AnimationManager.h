#ifndef ANIMATION_MANAGER_H
#define ANIMATION_MANAGER_H

#include <QHash>
#include <QPixmap>
#include <QString>
#include <QVector>

struct AnimationClip
{
    QVector<QPixmap> frames;
    int intervalMs = 40;

    bool isValid() const
    {
        return !frames.isEmpty() && intervalMs > 0;
    }
};

class AnimationManager
{
public:
    static AnimationManager *instance();

    void clear();
    void init();

    bool contains(const QString &name) const;
    const AnimationClip *animation(const QString &name) const;

    bool addAnimation(const QString &name,
                      const QString &framePrefix,
                      int start,
                      int end,
                      int numberWidth,
                      int intervalMs,
                      const QString &lastFrameName = QString());

    bool addAnimationReverse(const QString &name,
                             const QString &framePrefix,
                             int start,
                             int end,
                             int numberWidth,
                             int intervalMs,
                             const QString &lastFrameName = QString());

private:
    AnimationManager() = default;

private:
    QHash<QString, AnimationClip> m_clips;
};

#endif
