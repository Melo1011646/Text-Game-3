// StatSystem.cpp

#include <iostream>

#include "Player.h"

#include "Stats.h"
#include "Tool.h"
#include "Text.h"

using namespace std;

BasicStats SetBasicStats()
{
	int RemainingPoint = 250;

	int AddedHP = 0;
	int AddedMP = 0;
	int AddedPower = 0;
	int AddedDefence = 0;

	while (true)
	{
		InputHPMP(RemainingPoint, AddedHP, AddedMP, AddedPower, AddedDefence);

		if (RemainingPoint == -1)
		{
			RemainingPoint = 250;
			AddedHP = 0;
			AddedMP = 0;
			AddedPower = 0;
			AddedDefence = 0;
			continue;
		}

		InputPowerDefence(RemainingPoint, AddedHP, AddedMP, AddedPower, AddedDefence);

		if (RemainingPoint == -1)
		{
			RemainingPoint = 250;
			AddedHP = 0;
			AddedMP = 0;
			AddedPower = 0;
			AddedDefence = 0;
			continue;
		}

		if (RemainingPoint > 0)
		{
			PauseGame("잔여 포인트가 남아 있습니다. 추가로 분배합니다.");
			continue;
		}

		while (true)
		{
			int Confirm;

			system("cls");
			ShowStatConfirmMenu(AddedHP, AddedMP, AddedPower, AddedDefence);

			if (!(cin >> Confirm))
			{
				system("cls");
				ClearInputBuffer();
				PauseGame("숫자를 입력해주세요.");
				continue;
			}

			cin.ignore(1000, '\n');

			if (Confirm == 1)
			{
				BasicStats Stats;

				Stats.HP = AddedHP;
				Stats.MP = AddedMP;
				Stats.Power = AddedPower;
				Stats.Defence = AddedDefence;

				return Stats;
			}
			else if (Confirm == 2)
			{
				RemainingPoint = 250;
				AddedHP = 0;
				AddedMP = 0;
				AddedPower = 0;
				AddedDefence = 0;

				PauseGame("스탯 분배를 초기화합니다.");
				break;
			}
			else
			{
				PauseGame("잘못된 선택입니다.");
			}
		}
	}
}






// 스탯 찍는 함수
void InputHPMP(int& RemainingPoint, int& AddedHP, int& AddedMP, int AddedPower, int AddedDefence)
{
	int AddHP;
	int AddMP;

	while (true)
	{
		system("cls");
		ShowStatMenu(RemainingPoint, AddedHP, AddedMP, AddedPower, AddedDefence);

		if (AddedHP + RemainingPoint < 50 || AddedMP + RemainingPoint < 50)
		{
			PauseGame("남은 포인트로 체력/마나 조건을 만족할 수 없습니다. 스탯 분배를 다시 시작합니다.");
			RemainingPoint = -1;
			return;
		}

		cout << "체력 마나 순서로 추가 투자할 포인트 입력: ";

		if (!(cin >> AddHP >> AddMP))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (AddHP < 0 || AddMP < 0)
		{
			PauseGame("0 이상의 숫자를 입력해주세요.");
			continue;
		}

		if (AddHP + AddMP > RemainingPoint)
		{
			PauseGame("포인트가 부족합니다.");
			continue;
		}

		AddedHP += AddHP;
		AddedMP += AddMP;
		RemainingPoint -= AddHP + AddMP;

		if (AddedHP >= 50 && AddedMP >= 50)
		{
			break;
		}

		PauseGame("체력과 마나는 둘 다 50 이상이어야 합니다. 추가로 분배해주세요.");
	}
}

void InputPowerDefence(int& RemainingPoint, int AddedHP, int AddedMP, int& AddedPower, int& AddedDefence)
{
	int AddPower;
	int AddDefence;

	while (true)
	{
		system("cls");
		ShowStatMenu(RemainingPoint, AddedHP, AddedMP, AddedPower, AddedDefence);

		if (AddedPower + RemainingPoint < 50 || AddedDefence + RemainingPoint < 50)
		{
			PauseGame("남은 포인트로 공격력/방어력 조건을 만족할 수 없습니다. 스탯 분배를 다시 시작합니다.");
			RemainingPoint = -1;
			return;
		}

		cout << "공격력 방어력 순서로 추가 투자할 포인트 입력: ";

		if (!(cin >> AddPower >> AddDefence))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (AddPower < 0 || AddDefence < 0)
		{
			PauseGame("0 이상의 숫자를 입력해주세요.");
			continue;
		}

		if (AddPower + AddDefence > RemainingPoint)
		{
			PauseGame("포인트가 부족합니다.");
			continue;
		}

		AddedPower += AddPower;
		AddedDefence += AddDefence;
		RemainingPoint -= AddPower + AddDefence;

		if (AddedPower >= 50 && AddedDefence >= 50)
		{
			break;
		}

		PauseGame("공격력과 방어력은 둘 다 50 이상이어야 합니다. 추가로 분배해주세요.");
	}
}


void ManageStats(Player& P)
{
	while (true)
	{
		if (P.GetStatPoint() <= 0)
		{
			PauseGame("남은 스탯 포인트가 없습니다.");
			return;
		}

		system("cls");
		printStatus(P.GetName(), P.GetStatArray());

		std::cout << "===== 스탯 관리 =====\n\n";
		std::cout << "남은 스탯 포인트 : " << P.GetStatPoint() << "\n\n";
		std::cout << "1. HP 증가\n";
		std::cout << "2. MP 증가\n";
		std::cout << "3. 공격력 증가\n";
		std::cout << "4. 방어력 증가\n";
		std::cout << "5. 종료\n\n";

		int Select;
		int Value;

		std::cout << "선택 : ";

		if (!(std::cin >> Select))
		{
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		std::cin.ignore(1000, '\n');

		if (Select == 5)
		{
			return;
		}

		if (Select < 1 || Select > 4)
		{
			PauseGame("잘못된 선택입니다.");
			continue;
		}

		std::cout << "얼마나 투자하시겠습니까? : ";

		if (!(std::cin >> Value))
		{
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		std::cin.ignore(1000, '\n');

		if (Value <= 0)
		{
			PauseGame("1 이상의 숫자를 입력해주세요.");
			continue;
		}

		if (Value > P.GetStatPoint())
		{
			PauseGame("스탯 포인트가 부족합니다.");
			continue;
		}

		P.SetStat(Select - 1, P.GetStat(Select - 1) + Value);
		P.SetStatPoint(P.GetStatPoint() - Value);

		if (Select == 1)
		{
			P.SetHP(P.GetHP() + Value);
			PauseGame("HP가 증가했습니다.");
		}
		else if (Select == 2)
		{
			P.SetMP(P.GetMP() + Value);
			PauseGame("MP가 증가했습니다.");
		}
		else if (Select == 3)
		{
			PauseGame("공격력이 증가했습니다.");
		}
		else if (Select == 4)
		{
			PauseGame("방어력이 증가했습니다.");
		}
	}
}