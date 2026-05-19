// EnemyFactory.cpp

#include "EnemyFactory.h"
#include <cstdlib>

Enemy CreateRandomEnemy()
{
	int RandomEnemy = rand() % 100;

	if (RandomEnemy < 60)
	{
		return CreateSlime();
	}
	else
	{
		return CreateGoblin();
	}
}

Enemy CreateSlime()
{
	Enemy Slime;

	Slime.SetName("슬라임");

	Slime.SetMaxHP(3);

	Slime.SetDamage(70);
	Slime.SetDefense(100);

	Slime.SetEXP(30);

	return Slime;
}

Enemy CreateGoblin()
{
	Enemy Goblin;

	Goblin.SetName("고블린");

	Goblin.SetMaxHP(80);

	Goblin.SetDamage(95);
	Goblin.SetDefense(30);

	Goblin.SetEXP(45);

	return Goblin;
}