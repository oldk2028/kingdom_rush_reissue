#include "GameManager.h"

#include "Monster/BaseMonster.h"

GameManager *GameManager::instance()
{
    static GameManager manager;
    return &manager;
}

GameManager::GameManager(QObject *parent)
    : QObject(parent),
      m_gold(0),
      m_life(0),
      m_wave(0)
{
}

void GameManager::resetGame(int startGold, int startLife)
{
    m_gold = startGold;
    m_life = startLife;
    m_wave = 0;
    m_monsters.clear();

    emit goldChanged(m_gold);
    emit lifeChanged(m_life);
    emit waveChanged(m_wave);
}

int GameManager::gold() const
{
    return m_gold;
}

int GameManager::life() const
{
    return m_life;
}

int GameManager::wave() const
{
    return m_wave;
}

void GameManager::setWave(int wave)
{
    if (m_wave == wave) {
        return;
    }

    m_wave = wave;
    emit waveChanged(m_wave);
}

void GameManager::addGold(int amount)
{
    if (amount <= 0) {
        return;
    }

    m_gold += amount;
    emit goldChanged(m_gold);
}

bool GameManager::spendGold(int amount)
{
    if (amount < 0 || m_gold < amount) {
        return false;
    }

    m_gold -= amount;
    emit goldChanged(m_gold);
    return true;
}

void GameManager::loseLife(int amount)
{
    if (amount <= 0 || m_life <= 0) {
        return;
    }

    m_life -= amount;
    if (m_life < 0) {
        m_life = 0;
    }

    emit lifeChanged(m_life);
}

void GameManager::registerMonster(BaseMonster *monster)
{
    if (!monster) {
        return;
    }

    for (const QPointer<BaseMonster> &existing : m_monsters) {
        if (existing == monster) {
            return;
        }
    }

    m_monsters.push_back(QPointer<BaseMonster>(monster));
}

void GameManager::unregisterMonster(BaseMonster *monster)
{
    for (int i = m_monsters.size() - 1; i >= 0; --i) {
        if (m_monsters[i].isNull() || m_monsters[i] == monster) {
            m_monsters.removeAt(i);
        }
    }
}

QVector<QPointer<BaseMonster>> GameManager::monsters() const
{
    return m_monsters;
}
