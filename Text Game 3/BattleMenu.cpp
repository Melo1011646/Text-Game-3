// BattleMenu.cpp

#include <iostream>

#include "Player.h"
#include "Enemy.h"

#include "BattleMenu.h"
#include "BattleTool.h"
#include "Tool.h"

using namespace std;

void BattleBasicAttack(Player& P, Enemy& E)
{
	P.Attack(&E);

	if (E.GetHP() > 0)
	{
		ProcessEnemyAttack(P, E);
	}
}

void BattleSkillAttack(Player& P, Enemy& E)
{
	bool SkillSuccess = P.Skill(&E);

	if (!SkillSuccess)
	{
		return;
	}

	if (E.GetHP() > 0)
	{
		ProcessEnemyAttack(P, E);
	}
}

void BattleUseItem(Player& P, Enemy& E)
{
	if (P.GetInventorySize() <= 0)
	{
		PauseGame("인벤토리가 비어 있습니다.");
		return;
	}

	P.ShowInventory();

	int Select;

	cout << "사용할 아이템 번호: ";

	if (!(cin >> Select))
	{
		ClearInputBuffer();
		PauseGame("숫자를 입력해주세요.");
		return;
	}

	cin.ignore(1000, '\n');

	if (Select < 1 || Select > P.GetInventorySize())
	{
		PauseGame("잘못된 번호입니다.");
		return;
	}

	Item item = P.GetItem(Select - 1);

	if (item.effectType == ITEM_EFFECT_HP_RECOVER)
	{
		int BeforeHP = P.GetHP();

		P.SetHP(P.GetHP() + item.effectValue);

		PauseGame(item.name + " 사용! HP "
			+ std::to_string(BeforeHP)
			+ " -> "
			+ std::to_string((int)P.GetHP()));
	}
	else if (item.effectType == ITEM_EFFECT_MP_RECOVER)
	{
		int BeforeMP = P.GetMP();

		P.SetMP(P.GetMP() + item.effectValue);

		PauseGame(item.name + " 사용! MP "
			+ std::to_string(BeforeMP)
			+ " -> "
			+ std::to_string((int)P.GetMP()));
	}
	else
	{
		PauseGame("전투 중 사용할 수 없는 아이템입니다.");
		return;
	}

	P.RemoveItem(Select - 1);

	if (E.GetHP() > 0)
	{
		ProcessEnemyAttack(P, E);
	}
}