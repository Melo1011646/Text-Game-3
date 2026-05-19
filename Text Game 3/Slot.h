#pragma once

void ShowSlotList(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT);
bool HasCharacter(bool SlotUsed[], int MAX_SLOT);
bool HasEmptySlot(bool SlotUsed[], int MAX_SLOT);
void ShowSlotMessage(Player* SaveSlot[], bool SlotUsed[], int MAX_SLOT, const std::string& Message);