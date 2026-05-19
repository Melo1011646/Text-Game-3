// Player.h

#pragma once

#include <vector>
#include <string>


#include "Item.h"

class Enemy;

const int SIZE = 4;

class Player
{
public:
    Player(std::string name, int hp, int mp, int power, int defence);

    virtual ~Player() {}

    virtual void Attack(Enemy* enemy) = 0;
    virtual bool Skill(Enemy* enemy) = 0;
    virtual std::string GetSkillName() = 0;
    virtual std::string GetJobName() = 0;

    void SetName(std::string newName);
    std::string GetName();

    void SetLevel(int newLevel);
    int GetLevel();

    void SetEXP(double newEXP);
    double GetEXP();
    double GetMaxEXP();

    double ChangeEXP(double Value);

    void SetStatPoint(int newStatPoint);
    int GetStatPoint();

    void SetStat(int index, int value);
    int GetStat(int index);

    void SetHP(int newHP);
    void SetMP(int newMP);
    int GetHP();
    int GetMP();

    void SetMaxHP(int newMaxHP);
    void SetMaxMP(int newMaxMP);
    void SetPower(int newPower);
    void SetDefence(int newDefence);

    int GetMaxHP();
    int GetMaxMP();
    int GetPower();
    int GetDefence();

    int* GetStatArray();

    void AddItem(const Item& item);
    void ShowInventory() const;

    Item& GetItem(int Index);
    void RemoveItem(int Index);
    int GetInventorySize() const;

    int CountItem(std::string ItemName) const;
    bool HasItem(std::string ItemName, int Count) const;
    void RemoveItemByName(std::string ItemName, int Count);

protected:
    std::string Name = "";
    int Level = 1;
    double EXP = 0;
    double MaxEXP = 100;
    int StatPoint = 0;

    int HP = 1; // 현재 HP
    int MP = 1; // 현재 MP

    // stat[0] = 최대 HP
    // stat[1] = 최대 MP
    // stat[2] = 공격력
    // stat[3] = 방어력
    int stat[SIZE] = { 0, 0, 0, 0 };

private:
    std::vector<Item> inventory;
};