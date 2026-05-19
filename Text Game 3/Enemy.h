// Enemy.h

#pragma once
#include "Player.h"

class Enemy
{
public:
	// 이름
	void SetName(std::string NewName);
	std::string GetName();

	// HP
	void SetMaxHP(double NewMaxHP);

	double GetMaxHP();
	double GetHP();

	void ChangeHP(double Value);

	// 공격력
	void SetDamage(double NewDamage);
	double GetDamage();

	// 방어력
	void SetDefense(double NewDefense);
	double GetDefense();

	// 경험치
	void SetEXP(double NewEXP);
	double GetEXP();

	// 공격
	void Attack(Player* P);

private:
	std::string Name = "";
	std::string DropItemName = "";

	double MaxHP = 30;
	double HP = 30;

	double Damage = 5;
	double Defense = 0;

	double EXP = 20;

	int DropItemPrice = 0;
};