#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <QObject>
#include <QPointer>
#include <QVector>

class BaseMonster;


class GameManager : public QObject
{
    Q_OBJECT

public:
    static GameManager *instance();

    void resetGame(int startGold, int startLife);

    int gold() const;
    int life() const;
    int wave() const;

    void setWave(int wave);
    void addGold(int amount);
    bool spendGold(int amount);
    void loseLife(int amount = 1);

    void registerMonster(BaseMonster *monster);
    void unregisterMonster(BaseMonster *monster);
    QVector<QPointer<BaseMonster>> monsters() const;

signals:
    void goldChanged(int gold);
    void lifeChanged(int life);
    void waveChanged(int wave);

private:
    explicit GameManager(QObject *parent = nullptr);

private:
    int m_gold;
    int m_life;
    int m_wave;
    QVector<QPointer<BaseMonster>> m_monsters;
};

#endif
