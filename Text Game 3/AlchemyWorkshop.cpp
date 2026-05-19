// AlchemyWorkshop.cpp

#include <iostream>

#include "AlchemyWorkshop.h"
#include "Text.h"
#include "Tool.h"
#include "ItemFactory.h"

using namespace std;

AlchemyWorkshop::AlchemyWorkshop() // 이거는StartGame 에서 생성되게 조금 더 생각해 볼 부분 메모리
{
	Recipes.push_back({ CreateHPPotion(), CreateSlimeGel(), 2, CreateGoblinEar(), 1 });
	Recipes.push_back({ CreateMPPotion(), CreateManaHerb(), 1, CreateClearWater(), 1 });
	Recipes.push_back({ CreateStaminaPotion(), CreateHerb(), 1, CreateBerry(), 1 });
}

void AlchemyWorkshop::ShowAllRecipes()
{
	cout << "=== 전체 레시피 ===\n\n";
	// for it
	for (int i = 0; i < Recipes.size(); i++)
	{
		cout << "-> " << Recipes[i].resultPotion.name << ": " << Recipes[i].Material1.name << " x" << Recipes[i].MaterialCount1 << ", " << Recipes[i].Material2.name << " x" << Recipes[i].MaterialCount2 << "\n";
	}
}

void AlchemyWorkshop::SearchByName(string name)
{
	for (int i = 0; i < Recipes.size(); i++)
	{
		if (Recipes[i].resultPotion.name == name)
		{
			cout << "-> " << Recipes[i].resultPotion.name << ": " << Recipes[i].Material1.name << " x" << Recipes[i].MaterialCount1 << ", " << Recipes[i].Material2.name << " x" << Recipes[i].MaterialCount2 << "\n";
			return;
		}
	}

	cout << "찾을 수 없습니다.\n";
}

void AlchemyWorkshop::SearchByMaterial(string material)
{
	int Count = 0;

	for (int i = 0; i < Recipes.size(); i++)
	{
		if (Recipes[i].Material1.name == material || Recipes[i].Material2.name == material)
		{
			cout << "-> " << Recipes[i].resultPotion.name << " (" << Recipes[i].Material1.name << " x" << Recipes[i].MaterialCount1 << ", " << Recipes[i].Material2.name << " x" << Recipes[i].MaterialCount2 << ")\n";
			Count++;
		}
	}

	if (Count == 0)
	{
		cout << "찾을 수 없습니다.\n";
	}
	else
	{
		cout << "총 " << Count << "개의 레시피를 찾았습니다.\n";
	}
}


// 그래서 진짜 제작하는게 이거
void OpenPotionWorkshop(Player& P)
{
	AlchemyWorkshop Workshop;

	while (true)
	{
		system("cls");

		ShowPotionMenu();

		int Choice;

		cout << "선택: ";

		if (!(cin >> Choice))
		{
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (Choice == 0)
		{
			return;
		}

		system("cls");

		switch (Choice)
		{
		case 1:
			Workshop.ShowAllRecipes();
			break;

		case 2:
		{
			string Name;

			cout << "검색할 포션 이름: ";
			getline(cin, Name);

			Workshop.SearchByName(Name);

			break;
		}

		case 3:
		{
			string Material;

			cout << "검색할 재료: ";
			getline(cin, Material);

			Workshop.SearchByMaterial(Material);

			break;
		}

		case 4:
		{
			Workshop.ShowAllRecipes();

			int Select;

			cout << "\n제작할 포션 번호: ";

			if (!(cin >> Select))
			{
				ClearInputBuffer();
				PauseGame("숫자를 입력해주세요.");
				break;
			}

			cin.ignore(1000, '\n');

			Workshop.CraftPotion(P, Select - 1);

			break;
		}

		default:
			cout << "잘못된 선택입니다.\n";
			break;
		}

		PauseGame(" ");
	}
}

void AlchemyWorkshop::CraftPotion(Player& P, int Index)
{
	if (Index < 0 || Index >= Recipes.size())
	{
		PauseGame("잘못된 번호입니다.");
		return;
	}

	PotionRecipe recipe = Recipes[Index];

	if (!P.HasItem(recipe.Material1.name, recipe.MaterialCount1) || !P.HasItem(recipe.Material2.name, recipe.MaterialCount2))
	{
		PauseGame("재료가 부족합니다.");
		return;
	}

	P.RemoveItemByName(recipe.Material1.name, recipe.MaterialCount1);
	P.RemoveItemByName(recipe.Material2.name, recipe.MaterialCount2);

	P.AddItem(recipe.resultPotion);

	PauseGame(recipe.resultPotion.name + "을/를 제작했다!");
}