// Enemy.cpp

#include "Enemy.h"
#include <iostream>

// 이름

void Enemy::SetName(std::string NewName)
{
	Name = NewName;
}

std::string Enemy::GetName()
{
	return Name;
}

// HP

void Enemy::SetMaxHP(double NewMaxHP)
{
	MaxHP = NewMaxHP;
	HP = NewMaxHP;
}

double Enemy::GetMaxHP()
{
	return MaxHP;
}

double Enemy::GetHP()
{
	return HP;
}

void Enemy::ChangeHP(double Value)
{
	HP += Value;

	if (HP > MaxHP)
	{
		HP = MaxHP;
	}

	if (HP < 0)
	{
		HP = 0;
	}
}

// 공격력

void Enemy::SetDamage(double NewDamage)
{
	Damage = NewDamage;
}

double Enemy::GetDamage()
{
	return Damage;
}

// 방어력

void Enemy::SetDefense(double NewDefense)
{
	Defense = NewDefense;
}

double Enemy::GetDefense()
{
	return Defense;
}

// 경험치

void Enemy::SetEXP(double NewEXP)
{
	EXP = NewEXP;
}

double Enemy::GetEXP()
{
	return EXP;
}


void Enemy::Attack(Player* P)
{
	int FinalDamage = static_cast<int>(Damage) - P->GetDefence();

	if (FinalDamage <= 0)
	{
		FinalDamage = 1;
	}

	P->SetHP(P->GetHP() - FinalDamage);

	std::cout << Name << "의 공격!\n";
	std::cout << FinalDamage << "의 데미지를 입었다!\n";
}
