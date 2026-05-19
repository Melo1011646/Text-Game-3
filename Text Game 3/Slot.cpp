// Slot.cpp

#include <iostream>

#include "Player.h"

void ShowSlotList(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT)
{
	for (int i = 0; i < MAX_SLOT; i++)
	{
		std::cout << i + 1 << ". 슬롯 " << i + 1 << " : ";

		if (SlotUsed[i] == true && SaveSlot[i] != nullptr)
		{
			std::cout << SaveSlot[i]->GetName() // Player.cpp
				<< " [" << SaveSlot[i]->GetJobName() << "]" // 각 직업 cpp
				<< " Lv." << SaveSlot[i]->GetLevel() << "\n"; // Player.cpp
		}
		else
		{
			std::cout << "비어 있음\n";
		}
	}
}


// 저장된 캐릭터 존재 여부 확인
bool HasCharacter(bool SlotUsed[], int MAX_SLOT)
{
	for (int i = 0; i < MAX_SLOT; i++)
	{
		if (SlotUsed[i] == true)
		{
			return true;
		}
	}

	return false;
}


// 빈 슬롯 존재 여부 확인
bool HasEmptySlot(bool SlotUsed[], int MAX_SLOT)
{
	for (int i = 0; i < MAX_SLOT; i++)
	{
		if (SlotUsed[i] == false)
		{
			return true;
		}
	}

	return false;
}

// 슬롯 메시지 출력용
void ShowSlotMessage(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT, const std::string& Message)
{
	system("cls");

	ShowSlotList(SaveSlot, SlotUsed, MAX_SLOT); // MenuFunc.cpp

	std::cout << Message << "\n";
}