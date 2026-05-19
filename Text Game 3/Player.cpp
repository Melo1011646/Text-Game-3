// Player.cpp

#include <sstream>

#include "Player.h"

#include "Stats.h"
#include "Tool.h"

using namespace std;

Player::Player(string name, int hp, int mp, int power, int defence) // 생성자
{
    Name = name;

    stat[0] = hp;
    stat[1] = mp;
    stat[2] = power;
    stat[3] = defence;

    HP = stat[0];
    MP = stat[1];
}

double Player::ChangeEXP(double Value)
{
    EXP += Value;

    cout << "\n\n★ 전투 승리!\n";
    cout << "  -> 경험치 +" << (int)Value << " 획득! ";
    cout << "(현재 경험치: " << (int)EXP << "/" << (int)MaxEXP << ")\n";

    while (EXP >= MaxEXP)
    {
        EXP -= MaxEXP;

        int OldLevel = Level;

        Level++;

        SetMaxHP(GetMaxHP() + 10);
        SetMaxMP(GetMaxMP() + 5);
        SetPower(GetPower() + 5);
        StatPoint += 5;

        MaxEXP *= 1.1;

        cout << "====================================\n";
        cout << "레벨 업! Lv." << OldLevel << " -> Lv." << Level << "\n";
        cout << "HP +10, MP +5, 공격력 +5 증가!\n";
        cout << "자유 스탯 포인트 +5\n";
        cout << "다음 필요 경험치 : " << MaxEXP << "\n";
        cout << "====================================\n";

        PauseGame("");

        ManageStats(*this);
    }

    return EXP;
}

void Player::AddItem(const Item& item)
{
    inventory.push_back(item);
}

void Player::ShowInventory() const
{
    cout << "===== 인벤토리 =====\n";

    if (inventory.empty())
    {
        cout << "아이템이 없습니다.\n";
        return;
    }

    for (int i = 0; i < inventory.size(); i++)
    {
        cout << i + 1 << ". ";
        inventory[i].PrintInfo();
    }
}

// 이 아래 게터 세터
void Player::SetName(string newName)
{
    Name = newName;
}

string Player::GetName()
{
    return Name;
}

void Player::SetLevel(int newLevel)
{
    Level = newLevel;
}

int Player::GetLevel()
{
    return Level;
}

void Player::SetEXP(double newEXP)
{
    EXP = newEXP;
}

double Player::GetEXP()
{
    return EXP;
}

void Player::SetStatPoint(int newStatPoint)
{
    StatPoint = newStatPoint;
}

int Player::GetStatPoint()
{
    return StatPoint;
}

void Player::SetStat(int index, int value)
{
    if (0 <= index && index < SIZE)
    {
        stat[index] = value;
    }
}

int Player::GetStat(int index)
{
    if (0 <= index && index < SIZE)
    {
        return stat[index];
    }

    return 0;
}

int Player::GetMaxHP()
{
    return stat[0];
}

int Player::GetMaxMP()
{
    return stat[1];
}

int Player::GetPower()
{
    return stat[2];
}

int Player::GetDefence()
{
    return stat[3];
}

void Player::SetHP(int newHP)
{
    if (newHP < 0)
    {
        HP = 0;
    }
    else if (newHP > stat[0])
    {
        HP = stat[0];
    }
    else
    {
        HP = newHP;
    }
}

void Player::SetMP(int newMP)
{
    if (newMP < 0)
    {
        MP = 0;
    }
    else if (newMP > stat[1])
    {
        MP = stat[1];
    }
    else
    {
        MP = newMP;
    }
}

int Player::GetHP()
{
    return HP;
}

int Player::GetMP()
{
    return MP;
}

int* Player::GetStatArray()
{
    return stat;
}

double Player::GetMaxEXP()
{
    return MaxEXP;
}

void Player::SetMaxHP(int newMaxHP)
{
    stat[0] = newMaxHP;
}

void Player::SetMaxMP(int newMaxMP)
{
    stat[1] = newMaxMP;
}

void Player::SetPower(int newPower)
{
    stat[2] = newPower;
}

void Player::SetDefence(int newDefence)
{
    stat[3] = newDefence;
}



// 인벤토리 관련
Item& Player::GetItem(int Index)
{
    return inventory[Index];
}

void Player::RemoveItem(int Index)
{
    inventory.erase(inventory.begin() + Index);
}

int Player::GetInventorySize() const
{
    return inventory.size();
}

int Player::CountItem(string ItemName) const
{
    int Count = 0;

    for (const Item& item : inventory)
    {
        if (item.name == ItemName)
        {
            Count++;
        }
    }

    return Count;
}

bool Player::HasItem(string ItemName, int Count) const
{
    return CountItem(ItemName) >= Count;
}

void Player::RemoveItemByName(string ItemName, int Count)
{
    for (int i = inventory.size() - 1; i >= 0 && Count > 0; i--)
    {
        if (inventory[i].name == ItemName)
        {
            inventory.erase(inventory.begin() + i);
            Count--;
        }
    }
}