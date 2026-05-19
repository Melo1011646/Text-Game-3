// Magician.cpp

#include <iostream>

#include "tool.h"

#include "Enemy.h"
#include "Magician.h"

using namespace std;

Magician::Magician(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp + 30, power, defence)
{
}

void Magician::Attack(Enemy* enemy)
{
	int HitCount = 3;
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

	PauseGame("[마법사] 작은 불꽃들을 방출한다!\n\n" + HitMessage);

	PauseGame(enemy->GetName() + "은(는) 총 " + std::to_string(TotalDamage) + " 데미지를 받았다!\n");
}

bool Magician::Skill(Enemy* enemy)
{
	int CostMP = 50;
	int HitCount = 7;
	int TotalDamage = 0;

	if (GetMP() < CostMP)
	{
		PauseGame("MP가 부족합니다.\n");
		return false;
	}

	SetMP(GetMP() - CostMP);

	std::string HitMessage;

	for (int i = 0; i < HitCount; i++)
	{
		int Damage = ((GetPower() * 4) / HitCount) - enemy->GetDefense();

		if (Damage < 1)
		{
			Damage = 1;
		}

		enemy->ChangeHP(-Damage);

		TotalDamage += Damage;

		HitMessage += std::to_string(Damage) + " 데미지!\n";
	}

	PauseGame("[마법사] 커다란 불덩이가 연속으로 폭발한다!\n\n" + HitMessage);

	PauseGame(enemy->GetName() + "은(는) 총 " + std::to_string(TotalDamage) + " 데미지를 받았다!\n");
	return true;
}

string Magician::GetSkillName()
{
    return "파이어볼: 불덩이가 날아가 여러번 터진다./MP 50";
}

string Magician::GetJobName()
{
    return "마법사";
}