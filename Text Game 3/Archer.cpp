// Archer.cpp

#include <iostream>
#include <cstdlib>

#include "tool.h"

#include "Enemy.h"
#include "Archer.h"

using namespace std;

Archer::Archer(string name, int hp, int mp, int power, int defence) : Player(name, hp, mp, power + 30, defence)
{
}

void Archer::Attack(Enemy* enemy)
{
	int HitCount = 2;
	int TotalDamage = 0;

	std::string HitMessage;

	for (int i = 0; i < HitCount; i++)
	{
		int Damage = (GetPower() / HitCount) - enemy->GetDefense();

		if (Damage <= 0)
		{
			Damage = 1;
		}

		enemy->ChangeHP(-Damage);

		TotalDamage += Damage;

		HitMessage += std::to_string(Damage) + " 데미지!\n";
	}

	PauseGame("[아처] 연속으로 화살을 날린다!\n\n" + HitMessage);

	PauseGame(enemy->GetName() + "은(는) 총 " + std::to_string(TotalDamage) + " 데미지를 받았다!\n");
}

bool Archer::Skill(Enemy* enemy)
{
	int CostMP = 10;

	if (GetMP() < CostMP)
	{
		PauseGame("MP가 부족합니다.\n");
		return false;
	}

	SetMP(GetMP() - CostMP);

	int Damage = (GetPower() * 1.2);
	int Critical = rand() % 100;

	bool IsCritical = false;

	if (Critical < 27)
	{
		Damage = (Damage * 1.8);
		IsCritical = true;
	}

	Damage -= enemy->GetDefense();

	if (Damage < 1)
	{
		Damage = 1;
	}

	enemy->ChangeHP(-Damage);

	if (IsCritical)
	{
		PauseGame("[아처] 적의 급소를 맞췄다! -> " + enemy->GetName() + "에게 " + std::to_string(Damage) + " 데미지!\n");
	}
	else
	{
		PauseGame("[아처] 적의 몸통을 맞췄다! -> " + enemy->GetName() + "에게 " + std::to_string(Damage) + " 데미지!\n");
	}
	return true;
}

string Archer::GetSkillName()
{
    return "저격: 적의 급소를 노린다./MP 10";
}

string Archer::GetJobName()
{
    return "궁수";
}