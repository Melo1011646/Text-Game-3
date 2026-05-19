// MainMenu.h

#pragma once

#include "Player.h"

void CreateCharacter(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT);
void SelectCharacter(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT);
void DeleteCharacter(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT);
void ExitGame(Player* SaveSlot[], int MAX_SLOT);