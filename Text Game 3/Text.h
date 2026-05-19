// Text.h

#pragma once

#include <string>
#include <vector>

#include "Player.h"
#include "Enemy.h"

void printStatus(std::string name, int stat[]);
void printPlayerInfo(Player& P);
void PrintGaugeBar(int Current, int Max);

void PrintDot(const char* dot[], int height);
void ShowEnemyDot(Enemy& E);

void ShowMainMenu();
void ShowStatMenu(int RemainingPoint, int AddedHP, int AddedMP, int AddedPower, int AddedDefence);
void ShowStatConfirmMenu(int AddedHP, int AddedMP, int AddedPower, int AddedDefence);
void ShowTutorialMenu(int HPPotion, int MPPotion);
void ShowJobMenu();
void ShowGameMenu(Player& P, int ProgressCount);
void ShowMRandomMessage();
void ShowSRandomMessage();
void ShowBattleStatus(Player& P, Enemy& E);
void ShowBattleStatus(Player& P, std::vector<Enemy>& Enemies);
void ShowBattleMenu(Player& P);
void ShowPlayerInfo(Player& P);
void ShowPotionMenu();