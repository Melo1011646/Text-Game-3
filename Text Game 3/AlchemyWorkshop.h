// AlchemyWorkshop.h

#pragma once

#include <vector>
#include <string>
#include "Player.h"
#include "PotionRecipe.h"

class AlchemyWorkshop
{
public:
	AlchemyWorkshop();

	void ShowAllRecipes();
	void SearchByName(std::string name);
	void SearchByMaterial(std::string material);
	void CraftPotion(Player& P, int Index);

private:
	std::vector<PotionRecipe> Recipes;
};

void OpenPotionWorkshop(Player& P);