// Stats.h

#pragma once

#include "Player.h"

struct BasicStats
{
	int HP;
	int MP;
	int Power;
	int Defence;
};

void InputHPMP(int& RemainingPoint, int& AddedHP, int& AddedMP, int AddedPower, int AddedDefence);
void InputPowerDefence(int& RemainingPoint, int AddedHP, int AddedMP, int& AddedPower, int& AddedDefence);

BasicStats SetBasicStats();
void ManageStats(Player& P);