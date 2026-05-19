// MainMenu.cpp

#include <iostream>

#include "MainMenu.h"
#include "StartGame.h"
#include "Tool.h"
#include "Slot.h"
#include "Text.h"
#include "Stats.h"
#include "Tutorial.h"

#include "Player.h"
#include "Warrior.h"
#include "Magician.h"
#include "Paladin.h"
#include "Archer.h"

using namespace std;

void CreateCharacter(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT)
{
	system("cls");

	if (HasEmptySlot(SlotUsed, MAX_SLOT) == false)
	{
		ClearInputBuffer();
		PauseGame("모든 저장 슬롯이 가득 찼습니다.\n캐릭터를 삭제한 뒤 다시 생성해주세요.\n");
		return;
	}

	Player* P = nullptr;

	string Name;
	int Slot;
	int JobCode = 0;

	cout << "\n캐릭터의 이름을 입력해주세요: ";
	cin >> Name;
	cin.ignore(1000, '\n');

	BasicStats Stats = SetBasicStats();

	while (true)
	{
		system("cls");
		ShowJobMenu();

		cout << "선택: ";

		if (!(cin >> JobCode))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (JobCode >= 1 && JobCode <= 4)
		{
			break;
		}

		PauseGame("잘못된 선택입니다. 다시 입력해주세요.\n");
	}

	switch (JobCode)
	{
	case 1:
		P = new Warrior(Name, Stats.HP, Stats.MP, Stats.Power, Stats.Defence);
		break;

	case 2:
		P = new Magician(Name, Stats.HP, Stats.MP, Stats.Power, Stats.Defence);
		break;

	case 3:
		P = new Paladin(Name, Stats.HP, Stats.MP, Stats.Power, Stats.Defence);
		break;

	case 4:
		P = new Archer(Name, Stats.HP, Stats.MP, Stats.Power, Stats.Defence);
		break;
	}

	if (P == nullptr)
	{
		PauseGame("캐릭터 생성에 실패했습니다.\n");
		return;
	}

	int stat[SIZE] = { P->GetMaxHP(), P->GetMaxMP(), P->GetPower(), P->GetDefence() }; // 만든 P 객체에서 배열을 들고온걸 int stat에 복사
	printStatus(P->GetName(), stat); // 이름도 들고오고 프린팅

	PauseGame("초기 스탯 분배가 완료되었습니다.\n");

	while (true)
	{
		system("cls");
		cout << "\n저장할 슬롯을 선택해주세요.\n";
		ShowSlotList(SaveSlot, SlotUsed, MAX_SLOT);

		cout << "선택: ";

		if (!(cin >> Slot))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (Slot < 1 || Slot > MAX_SLOT)
		{
			PauseGame("잘못된 슬롯입니다.\n");
			continue;
		}

		if (SlotUsed[Slot - 1] == true)
		{
			PauseGame("이미 캐릭터가 있는 슬롯입니다. 다른 슬롯을 선택해주세요.\n");
			continue;
		}

		Tutorial(*P);

		SaveSlot[Slot - 1] = P;
		SlotUsed[Slot - 1] = true;

		cout << "\n캐릭터가 슬롯 " << Slot << "에 저장되었습니다.\n";
		ShowPlayerInfo(*SaveSlot[Slot - 1]);
		PauseGame("게임을 시작합니다.\n");

		StartGame(*SaveSlot[Slot - 1]);

		break;
	}
}






// 2번 분기 캐릭터 선택
void SelectCharacter(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT)
{
	system("cls");

	int Slot;

	if (HasCharacter(SlotUsed, MAX_SLOT) == false)
	{
		PauseGame("저장된 캐릭터가 없습니다.");
		return;
	}

	while (true)
	{
		system("cls");
		ShowSlotList(SaveSlot, SlotUsed, MAX_SLOT);

		cout << "시작할 슬롯을 선택해주세요: ";

		if (!(cin >> Slot))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (Slot >= 1 && Slot <= MAX_SLOT && SlotUsed[Slot - 1] == true)
		{
			PauseGame("모험을 시작합니다.");
			StartGame(*SaveSlot[Slot - 1]);
			break;
		}

		PauseGame("비어있거나 잘못된 슬롯입니다.");
	}
}








// 3번 분기 캐릭터 제거
void DeleteCharacter(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT)
{
	system("cls");

	int Slot;

	if (HasCharacter(SlotUsed, MAX_SLOT) == false)
	{
		PauseGame("저장된 캐릭터가 없습니다.");
		return;
	}

	while (true)
	{
		system("cls");
		ShowSlotList(SaveSlot, SlotUsed, MAX_SLOT);

		cout << "삭제할 슬롯을 선택해주세요: ";

		if (!(cin >> Slot))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n');

		if (Slot < 1 || Slot > MAX_SLOT)
		{
			PauseGame("잘못된 슬롯입니다. 다시 입력해주세요.");
			continue;
		}

		if (SlotUsed[Slot - 1] == false)
		{
			PauseGame("이미 비어있는 슬롯입니다.");
			continue;
		}

		delete SaveSlot[Slot - 1];
		SaveSlot[Slot - 1] = nullptr;
		SlotUsed[Slot - 1] = false;

		PauseGame("슬롯 " + std::to_string(Slot) + "의 캐릭터를 삭제했습니다.");
		break;
	}
}





// 4번 분기 게임 종료 + 힙 메모리 딜리트
void ExitGame(Player* SaveSlot[], int MAX_SLOT)
{
	system("cls");

	for (int i = 0; i < MAX_SLOT; i++)
	{
		delete SaveSlot[i];
		SaveSlot[i] = nullptr;
	}

	std::cout << "\n게임을 종료합니다.\n";
	std::cin.get();
}