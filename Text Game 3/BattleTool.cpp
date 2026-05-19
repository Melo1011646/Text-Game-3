// BattleTool.cpp

#include "Player.h"
#include "Enemy.h"

#include "Item.h"
#include "BattleTool.h"
#include "Tool.h"

// Enemy가 죽었을 때 보상 처리
void ProcessEnemyDeath(Player& P, Enemy& E)
{
	PauseGame(E.GetName() + "를 처치했다!");

	Item droppedItem = CreateDropItem(E.GetName());

	P.AddItem(droppedItem);

	PauseGame("\"" + droppedItem.name + "\" 을/를 얻었다!\n판매 가격: " + std::to_string(droppedItem.price) + "G");

	P.ChangeEXP(E.GetEXP());
}

// 적 반격 처리
bool ProcessEnemyAttack(Player& P, Enemy& E)
{
	double EnemyDamage = E.GetDamage() - P.GetDefence();

	bool IsBlocked = false;

	if (EnemyDamage < 1)
	{
		EnemyDamage = 1;
		IsBlocked = true;
	}

	P.SetHP(P.GetHP() - EnemyDamage);

	if (IsBlocked == true)
	{
		PauseGame(E.GetName() + "의 공격!\n공격 대부분이 튕겨나갔다!\n" + P.GetName() + "은 1 데미지만 받았다!");
	}
	else
	{
		PauseGame(E.GetName() + "의 공격!\n" + P.GetName() + "은 " + std::to_string((int)EnemyDamage) + " 데미지를 받았다!");
	}

	if (P.GetHP() <= 0)
	{
		PauseGame("\n" + P.GetName() + "은 쓰러졌다...");
		PauseGame("...\n");
		PauseGame("...\n");
		PauseGame("눈을 떠보니 " + P.GetName() + "는 다시 감옥으로 돌아와 있었다.\n");
		return false;
	}

	return true;
}