// BattleSystem.cpp

#include <iostream>

#include "Player.h"
#include "Enemy.h"

#include "Tool.h"
#include "Text.h"
#include "BattleTool.h"
#include "BattleMenu.h"

using namespace std;

bool Battle(Player& P, Enemy& E)
{
	int BattleMenu;

	while (P.GetHP() > 0 && E.GetHP() > 0)
	{
		system("cls");

		ShowEnemyDot(E);
		cout << "\n";
		ShowBattleStatus(P, E);
		ShowBattleMenu(P);

		if (!(cin >> BattleMenu))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		switch (BattleMenu)
		{
		case 1:
			BattleBasicAttack(P, E);
			break;

		case 2:
			BattleSkillAttack(P, E);
			break;

		case 3:
			BattleUseItem(P, E);
			break;

		case 4:
			PauseGame("도망쳤다.");
			return true;

		default:
			PauseGame("잘못된 선택입니다.");
			break;
		}
	}

	if (E.GetHP() <= 0)
	{
		ProcessEnemyDeath(P, E);
		return true;
	}

	if (P.GetHP() <= 0)
	{
		PauseGame("패배했다...");
		return false;
	}

	return false;
}