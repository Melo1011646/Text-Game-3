// Paladin.cpp

#include <iostream>

#include "tool.h"

#include "Enemy.h"
#include "Paladin.h"

using namespace std;

Paladin::Paladin(string name, int hp, int mp, int power, int defence) : Player(name, hp, mp, power, defence + 30) // 생성자
{
}

void Paladin::Attack(Enemy* enemy)
{
    int Damage = GetPower() - (int)enemy->GetDefense();

    if (Damage <= 0)
    {
        Damage = 1;
    }

    enemy->ChangeHP(-Damage);

    PauseGame("[팔라딘] 망치를 휘두른다! -> " + enemy->GetName() + "에게 " + std::to_string(Damage) + " 데미지!\n");
}

bool Paladin::Skill(Enemy* enemy)
{
	int CostMP = 25;
	int HealAmount = 50;

	if (GetMP() < CostMP)
	{
		PauseGame("MP가 부족합니다.\n");
		return false;
	}

	SetMP(GetMP() - CostMP);
	SetHP(GetHP() + HealAmount);

	int Damage = (GetPower() * 1.2);

	Damage -= enemy->GetDefense();

	if (Damage < 1)
	{
		Damage = 1;
	}

	enemy->ChangeHP(-Damage);

	PauseGame("[팔라딘] 묵직한 강타! -> " + enemy->GetName() + "에게 " + std::to_string(Damage) + " 데미지! / HP " + std::to_string(HealAmount) + " 회복!\n");
	return true;
}

string Paladin::GetSkillName()
{
    return "성광타: 공격과 함께 피로가 날아간다./MP 25";
}

string Paladin::GetJobName()
{
    return "성기사";
}