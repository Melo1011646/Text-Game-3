// Warrior.cpp

#include <iostream>

#include "tool.h"

#include "Enemy.h"
#include "Warrior.h"

using namespace std;

Warrior::Warrior(string name, int hp, int mp, int power, int defence) : Player(name, hp + 30, mp, power, defence) // 생성자
{
}

void Warrior::Attack(Enemy* enemy)
{
    int Damage = GetPower() - (int)enemy->GetDefense();

    if (Damage <= 0)
    {
        Damage = 1;
    }

    enemy->ChangeHP(-Damage);

	PauseGame("[전사] 장검을 휘두른다! -> " + enemy->GetName() + "에게 " + std::to_string(Damage) + " 데미지!\n");

}

bool Warrior::Skill(Enemy* enemy)
{
	int CostMP = 20;

	if (GetMP() < CostMP)
	{
		PauseGame("MP가 부족합니다.\n");
		return false;
	}

	SetMP(GetMP() - CostMP);

	int Damage = (GetPower() * 1.8);

	Damage -= enemy->GetDefense();

	if (Damage < 1)
	{
		Damage = 1;
	}

	enemy->ChangeHP(-Damage);

	PauseGame("[전사] 강력한 일격이 적을 가른다! -> " + enemy->GetName() + "에게 " + std::to_string(Damage) + " 데미지!\n");

	return true;
}

string Warrior::GetSkillName()
{
    return "강타: 혼신을 다한 일격/MP 20";
}

string Warrior::GetJobName()
{
    return "전사";
}