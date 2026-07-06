#include "SaveManager.h"

#include <QSettings>
#include <QtGlobal>

namespace
{
constexpr const char *kOrganization = "kingdon_rush_qt";
constexpr const char *kApplication = "kingdon_rush";

QSettings makeSettings()
{
    return QSettings(QString::fromLatin1(kOrganization),
                     QString::fromLatin1(kApplication));
}
}

SaveManager *SaveManager::instance()
{
    static SaveManager manager;
    return &manager;
}

int SaveManager::currentSlot() const
{
    return m_currentSlot;
}

QString SaveManager::slotGroupName(int slot) const
{
    return QStringLiteral("slot%1").arg(slot);
}

QString SaveManager::levelStarsKey(int levelId) const
{
    return QStringLiteral("level%1Stars").arg(levelId);
}

void SaveManager::ensureValidSlot(int slot) const
{
    Q_ASSERT(slot >= 1 && slot <= SlotCount);
    Q_UNUSED(slot);
}

void SaveManager::ensureValidLevel(int levelId) const
{
    Q_ASSERT(levelId >= 0 && levelId < CampaignLevelCount);
    Q_UNUSED(levelId);
}

SaveSlotInfo SaveManager::slotInfo(int slot) const
{
    ensureValidSlot(slot);

    QSettings settings = makeSettings();
    settings.beginGroup(slotGroupName(slot));

    SaveSlotInfo info;
    info.slot = slot;
    info.exists = settings.value(QStringLiteral("exists"), false).toBool();
    info.unlockedLevel = settings.value(QStringLiteral("unlockedLevel"), 0).toInt();
    info.unlockedLevel = qBound(0, info.unlockedLevel, CampaignLevelCount - 1);


    info.level0Stars = qBound(0,
                              qMax(settings.value(QStringLiteral("level0Stars"), 0).toInt(),
                                   settings.value(levelStarsKey(0), 0).toInt()),
                              3);

    int sum = info.level0Stars;
    for (int level = 1; level < CampaignLevelCount; ++level) {
        sum += qBound(0, settings.value(levelStarsKey(level), 0).toInt(), 3);
    }
    info.totalStars = qBound(0, sum, TotalCampaignStars);

    settings.endGroup();
    return info;
}

void SaveManager::selectSlot(int slot)
{
    ensureValidSlot(slot);
    m_currentSlot = slot;

    QSettings settings = makeSettings();
    settings.beginGroup(slotGroupName(slot));

    if (!settings.value(QStringLiteral("exists"), false).toBool()) {
        settings.setValue(QStringLiteral("exists"), true);
        settings.setValue(QStringLiteral("unlockedLevel"), 0);
        settings.setValue(QStringLiteral("level0Stars"), 0);
        settings.setValue(levelStarsKey(0), 0);
        settings.setValue(QStringLiteral("totalStars"), 0);
    }

    settings.endGroup();
    settings.sync();
}

void SaveManager::deleteSlot(int slot)
{
    ensureValidSlot(slot);

    QSettings settings = makeSettings();
    settings.beginGroup(slotGroupName(slot));
    settings.remove(QString());
    settings.endGroup();
    settings.sync();

    if (m_currentSlot == slot) {
        m_currentSlot = 1;
    }
}

void SaveManager::recordLevelResult(int levelId, int stars)
{
    if (levelId < 0 || levelId >= CampaignLevelCount || stars <= 0) {
        return;
    }

    stars = qBound(0, stars, 3);
    selectSlot(m_currentSlot);

    QSettings settings = makeSettings();
    settings.beginGroup(slotGroupName(m_currentSlot));

    const QString starKey = levelStarsKey(levelId);
    const int oldStars = qBound(0, settings.value(starKey, 0).toInt(), 3);
    const int bestStars = qMax(oldStars, stars);
    settings.setValue(starKey, bestStars);

    if (levelId == 0) {

        const int oldLegacyStars = qBound(0, settings.value(QStringLiteral("level0Stars"), 0).toInt(), 3);
        settings.setValue(QStringLiteral("level0Stars"), qMax(oldLegacyStars, bestStars));
    }

    const int oldUnlocked = settings.value(QStringLiteral("unlockedLevel"), 0).toInt();
    const int nextUnlocked = qMin(levelId + 1, CampaignLevelCount - 1);
    settings.setValue(QStringLiteral("unlockedLevel"), qMax(oldUnlocked, nextUnlocked));

    int sum = 0;
    for (int level = 0; level < CampaignLevelCount; ++level) {
        if (level == 0) {
            sum += qBound(0,
                          qMax(settings.value(QStringLiteral("level0Stars"), 0).toInt(),
                               settings.value(levelStarsKey(0), 0).toInt()),
                          3);
        } else {
            sum += qBound(0, settings.value(levelStarsKey(level), 0).toInt(), 3);
        }
    }
    settings.setValue(QStringLiteral("totalStars"), qBound(0, sum, TotalCampaignStars));

    settings.endGroup();
    settings.sync();
}

int SaveManager::levelStars(int slot, int levelId) const
{
    ensureValidSlot(slot);
    ensureValidLevel(levelId);

    QSettings settings = makeSettings();
    settings.beginGroup(slotGroupName(slot));

    int result = settings.value(levelStarsKey(levelId), 0).toInt();
    if (levelId == 0) {
        result = qMax(result, settings.value(QStringLiteral("level0Stars"), 0).toInt());
    }

    settings.endGroup();
    return qBound(0, result, 3);
}

int SaveManager::totalStars(int slot) const
{
    return slotInfo(slot).totalStars;
}

bool SaveManager::isLevelUnlocked(int slot, int levelId) const
{
    ensureValidSlot(slot);
    ensureValidLevel(levelId);

    const SaveSlotInfo info = slotInfo(slot);
    return info.exists && levelId <= info.unlockedLevel;
}
