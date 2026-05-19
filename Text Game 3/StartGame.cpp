#include <iostream>
#include <cstdlib>
#include <ctime>

#include "Player.h"

#include "StartGame.h"
#include "Enemy.h"
#include "EnemyFactory.h"
#include "Battle.h"
#include "AlchemyWorkshop.h"
#include "Tool.h"
#include "Text.h"
#include "Stats.h"

using namespace std;

void StartGame(Player& P)
{
	srand((unsigned int)time(NULL));
	int GameMenu;
	int ProgressCount = 0;

	while (true)
	{
		system("cls");
		printPlayerInfo(P);
		ShowMRandomMessage();
		ShowGameMenu(P, ProgressCount);

		if (!(cin >> GameMenu))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		switch (GameMenu)
		{
		case 1:
		{
			system("cls");

			ProgressCount++;

			int Event = rand() % 100;

			cout << "앞으로 전진했다.\n";
			cout << "현재 진행 횟수 : " << ProgressCount << "\n\n";

			if (Event < 60)
			{
				Enemy Monster = CreateRandomEnemy();

				cout << Monster.GetName() << "을/를 만났다!\n";
				cin.get();

				if (Battle(P, Monster) == false)
				{
					ProgressCount = 0;
				}
			}
			else
			{
				cout << "아무 일도 일어나지 않았다.\n";
				cin.get();
			}

			int RecoverMP = static_cast<int>(P.GetMaxMP() * 0.1 + 0.5);

			if (RecoverMP < 1)
			{
				RecoverMP = 1;
			}

			P.SetMP(P.GetMP() + RecoverMP);

			cout << "\n시간 경과에 따라 마나가 " << RecoverMP << " 회복되었습니다.\n";
			cin.get();

			break;
		}

		case 2:
		{
			system("cls");

			int RestEvent = rand() % 100;

			int RecoverHP = static_cast<int>(P.GetMaxHP() * 0.5 + 0.5);
			int RecoverMP = static_cast<int>(P.GetMaxMP() * 0.5 + 0.5);

			if (RecoverHP < 1)
			{
				RecoverHP = 1;
			}

			if (RecoverMP < 1)
			{
				RecoverMP = 1;
			}

			P.SetHP(P.GetHP() + RecoverHP);
			P.SetMP(P.GetMP() + RecoverMP);

			cout << "잠시 쉬었다.\n";
			cout << "체력과 마나가 최대치의 50%만큼 회복되었습니다.\n\n";

			if (RestEvent < 30)
			{
				PauseGame("하지만 쉬는 도중 몬스터에게 습격당했다!");

				Enemy Monster = CreateRandomEnemy();

				cout << Monster.GetName() << "이/가 나타났다!\n";
				cin.get();

				if (Battle(P, Monster) == false)
				{
					ProgressCount = 0;
				}
			}
			else
			{
				PauseGame("무사히 휴식을 마쳤다.");
			}

			break;
		}

		case 3:
		{
			int MenuSelect;

			while (true)
			{
				system("cls");

				ShowPlayerInfo(P);

				ShowSRandomMessage();

				cout << "===== 메뉴 =====\n\n";
				cout << "1. 스탯 분배\n";
				cout << "2. 인벤토리\n";
				cout << "3. 포션 제작소\n";
				cout << "4. 돌아가기\n\n";
				cout << "선택 : ";

				if (!(cin >> MenuSelect))
				{
					system("cls");
					ClearInputBuffer();
					PauseGame("숫자를 입력해주세요.");
					continue;
				}

				cin.ignore(1000, '\n');

				switch (MenuSelect)
				{
				case 1:
					ManageStats(P);
					break;

				case 2:
					system("cls");
					P.ShowInventory();
					PauseGame(" ");
					break;

				case 3:
					system("cls");
					OpenPotionWorkshop(P);
					break;

				case 4:
					break;

				default:
					PauseGame("잘못된 선택입니다.");
					continue;
				}

				if (MenuSelect == 4)
				{
					break;
				}
			}

			break;
		}

		case 4:
		{
			if (ProgressCount <= 0)
			{
				PauseGame("익숙한 감옥의 돌로 된 침대가 나를 반긴다.");
			}
			else
			{
				ProgressCount--;
				PauseGame("조심스럽게 뒤로 물러났다.");
			}

			break;
		}

		case 5:
			PauseGame("메인 메뉴로 돌아갑니다.");
			return;

		default:
			PauseGame("잘못된 선택입니다.");
			break;
		}
	}
}