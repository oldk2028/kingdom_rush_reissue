#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <QString>

struct SaveSlotInfo
{
    int slot = 0;
    bool exists = false;
    int unlockedLevel = 0;
    int level0Stars = 0;
    int totalStars = 0;
};

class SaveManager
{
public:
    static SaveManager *instance();

    static constexpr int SlotCount = 3;
    static constexpr int CampaignLevelCount = 13;
    static constexpr int TotalCampaignStars = 39;

    int currentSlot() const;
    SaveSlotInfo slotInfo(int slot) const;

    void selectSlot(int slot);
    void deleteSlot(int slot);
    void recordLevelResult(int levelId, int stars);

    int levelStars(int slot, int levelId) const;
    int totalStars(int slot) const;
    bool isLevelUnlocked(int slot, int levelId) const;

private:
    SaveManager() = default;

    QString slotGroupName(int slot) const;
    QString levelStarsKey(int levelId) const;
    void ensureValidSlot(int slot) const;
    void ensureValidLevel(int levelId) const;

private:
    int m_currentSlot = 1;
};

#endif
