// Text.cpp

#include <iostream>
#include <vector>

#include "Player.h"
#include "Enemy.h"

#include "Text.h"
#include "Enemy.h"
#include "Item.h"

using namespace std;

//느끼는게... 이런 텍스트는 한곳에 몰아두면 나중에 다른 언어로 번역하기 편하지 않을까? 조금 귀찮아도 모든 텍스트를 한 곳에 모운다면...

void printStatus(string name, int stat[])
{
	cout << "========== 캐릭터 정보 ==========\n";
	cout << "이름   : " << name << "\n";
	cout << "HP     : " << stat[0] << "\n";
	cout << "MP     : " << stat[1] << "\n";
	cout << "공격력 : " << stat[2] << "\n";
	cout << "방어력 : " << stat[3] << "\n";
}

void printPlayerInfo(Player& P)
{
	cout << "===========================================\n";
	cout << P.GetName() << " [Lv." << P.GetLevel() << "] [공 " << P.GetPower() << "] [방 " << P.GetDefence() << "]\n";
	cout << "[HP " << P.GetHP() << " / " << P.GetMaxHP() << "] ";
	PrintGaugeBar(P.GetHP(), P.GetMaxHP());
	cout << "\n";

	cout << "[MP " << P.GetMP() << " / " << P.GetMaxMP() << "] ";
	PrintGaugeBar(P.GetMP(), P.GetMaxMP());
	cout << "\n";
	cout << "===========================================\n\n";
}


// 와 체력 게이지 아시는 구나
void PrintGaugeBar(int Current, int Max)
{
	int BarCount = (Current * 10) / Max;

	for (int i = 0; i < BarCount; i++)
	{
		cout << "■";
	}

	for (int i = BarCount; i < 10; i++)
	{
		cout << "□";
	}
}

// 메인 메뉴 출력
void ShowMainMenu()
{
	cout << "===========================================\n";
	cout << "        [ 던전 탈출 텍스트 RPG ]\n";
	cout << "===========================================\n\n";

	cout << "무엇을 하시겠습니까?\n";
	cout << "1. 새 캐릭터 생성\n";
	cout << "2. 저장 슬롯에서 시작\n";
	cout << "3. 캐릭터 제거\n";
	cout << "4. 게임 종료\n\n";

	cout << "선택: ";
}

// 초기 스탯 분배 화면 출력
void ShowStatMenu(int RemainingPoint, int AddedHP, int AddedMP, int AddedPower, int AddedDefence)
{
	cout << "========== 초기 스탯 분배 ==========\n\n";

	cout << "잔여 포인트 : " << RemainingPoint << "\n\n";

	cout << "[현재 투자값]\n";
	cout << "체력   : +" << AddedHP << "  (" << AddedHP << " 포인트)\n";
	cout << "마나   : +" << AddedMP << "  (" << AddedMP << " 포인트)\n";
	cout << "공격력 : +" << AddedPower << "  (" << AddedPower << " 포인트)\n";
	cout << "방어력 : +" << AddedDefence << "  (" << AddedDefence << " 포인트)\n\n";

	cout << "※ 조건 (모든 스탯은 50 이상일 것)\n\n";
	cout << "※ 입력 예시 : 5 5\n";
}

// 캐릭터 제작 텍스트 압축
void ShowStatConfirmMenu(int AddedHP, int AddedMP, int AddedPower, int AddedDefence)
{
	cout << "체력   : " << AddedHP << "\n";
	cout << "마나   : " << AddedMP << "\n";
	cout << "공격력 : " << AddedPower << "\n";
	cout << "방어력 : " << AddedDefence << "\n\n";

	cout << "이 스탯으로 시작하시겠습니까?\n\n";
	cout << "1. 네     (직업 선택으로)\n";
	cout << "2. 아니오 (스탯 재분배)\n\n";
	cout << "선택: ";
}

// 튜토때 쓸 텍스트 압축
void ShowTutorialMenu(int HPPotion, int MPPotion)
{
	cout << "===== 튜토리얼 아이템 체험 =====\n\n";

	cout << "HP 포션: " << HPPotion << "개\n";
	cout << "MP 포션: " << MPPotion << "개\n\n";

	cout << "1. HP 회복 포션 사용\n";
	cout << "2. MP 회복 포션 사용\n";
	cout << "3. 공격력 2배 체험\n";
	cout << "4. 방어력 2배 체험\n";
	cout << "5. 현재 능력치 확인\n";
	cout << "0. 게임 시작\n\n";

	cout << "선택: ";
}

// 직업 선택 메뉴 출력
void ShowJobMenu()
{
	cout << "\n직업을 선택해주세요.\n";
	cout << "1. 전사   (+ 30 체력)\n";
	cout << "2. 마법사 (+ 30 마나)\n";
	cout << "3. 성기사 (+ 30 방어)\n";
	cout << "4. 궁수   (+ 30 공격)\n";
}

// 게임 시스템에 쓸 텍스트 압축
void ShowGameMenu(Player& P, int ProgressCount)
{
	cout << "======= 선택지 =======\n\n";

	cout << P.GetName() << "의 모험\n";
	cout << "진행 횟수 : " << ProgressCount << "\n\n";

	cout << "1. 전진한다\n";
	cout << "2. 쉬기로 했다\n";
	cout << "3. 메뉴\n";
	cout << "4. 후퇴한다\n";
	cout << "5. 메인 메뉴로 돌아가기\n\n";

	cout << "선택: ";
}

// 랜덤 메세지
void ShowMRandomMessage()
{
	int RandomMessage = rand() % 5;

	switch (RandomMessage)
	{
	case 0:
		cout << "차가운 바람이 던전 입구를 스쳐간다...\n\n";
		break;

	case 1:
		cout << "누군가 당신을 지켜보고 있는 기분이 든다.\n\n";
		break;

	case 2:
		cout << "멀리서 쇠사슬 끌리는 소리가 들린다.\n\n";
		break;

	case 3:
		cout << "오늘도 살아남을 수 있을까?\n\n";
		break;

	case 4:
		cout << "횃불의 불빛이 희미하게 흔들린다.\n\n";
		break;
	}
}

void ShowSRandomMessage()
{
	int RandomMessage = rand() % 5;

	switch (RandomMessage)
	{
	case 0:
		cout << "몸 상태가 좋지 않다...\n\n";
		break;

	case 1:
		cout << "배가 고프다.\n\n";
		break;

	case 2:
		cout << "어딘가에서 물 떨어지는 소리가 들린다.\n\n";
		break;

	case 3:
		cout << "숨을 죽이고 주변을 살핀다.\n\n";
		break;

	case 4:
		cout << "차가운 공기가 피부를 스친다.\n\n";
		break;
	}
}

// 플레이어와 적의 현재 상태 출력
void ShowBattleStatus(Player& P, Enemy& E)
{

	cout << E.GetName() << " HP : " << E.GetHP() << " / " << E.GetMaxHP() << " ";
	PrintGaugeBar(E.GetHP(), E.GetMaxHP());

	cout << "\n\n";

	cout << "===== 전투 =====\n\n";

	cout << "[" << P.GetJobName() << "]" << P.GetName() << " HP : " << P.GetHP() << " / " << P.GetMaxHP() << " ";
	PrintGaugeBar(P.GetHP(), P.GetMaxHP());
	cout << "   MP : " << P.GetMP() << " / " << P.GetMaxMP() << " ";
	PrintGaugeBar(P.GetMP(), P.GetMaxMP());

	cout << "\n\n";
}

// 다대 일
void ShowBattleStatus(Player& P, vector<Enemy>& Enemies)
{
	for (int i = 0; i < Enemies.size(); i++)
	{
		cout << i + 1 << ". " << Enemies[i].GetName() << " HP : " << Enemies[i].GetHP() << " / " << Enemies[i].GetMaxHP() << " ";
		PrintGaugeBar(Enemies[i].GetHP(), Enemies[i].GetMaxHP());

		cout << "\n\n";
	}

	cout << "========== 전투 ==========\n\n";

	cout << "[" << P.GetJobName() << "]" << P.GetName() << " HP : " << P.GetHP() << " / " << P.GetMaxHP() << " ";
	PrintGaugeBar(P.GetHP(), P.GetMaxHP());
	cout << "   MP : " << P.GetMP() << " / " << P.GetMaxMP() << " ";
	PrintGaugeBar(P.GetMP(), P.GetMaxMP());

	cout << "\n\n";
}










const char* SlimeFrame1[] =
{
	"                          ",
	"        @@@@@@@@@@@       ",
	"    @@@@******.....@@@    ",
	"  @@****......      ..@@  ",
	" @@****........      ..@@ ",
	"@@******...............*@@",
	"@@********............**@@",
	"@@************.....*****@@",
	"  @@******************@@  ",
	"    @@@@@@@@@@@@@@@@@@    "
};

const char* GoblinFrame1[] =
{
	"            ==#####==.        ",
	"         :%+*********%-.      ",
	"       .@+*************%      ",
	"      .%+***************%.    ",
	"      %+************_=/^*%*%*%",
	"@%%%..%+*+**^=-_**BB%(0)*%**%.",
	".@+**+****%%(0)***\\ \\:::%*==  ",
	" .%%**%%***+::::********.%    ",
	"         ^@********.-O-.%.    ",
	"           +%********.%%.     "
};

void PrintDot(const char* dot[], int height)
{
	for (int i = 0; i < height; i++)
	{
		cout << dot[i] << "\n";
	}
}

void ShowEnemyDot(Enemy& E)
{
	if (E.GetName() == "슬라임")
	{
		PrintDot(SlimeFrame1, 10);
	}
	else if (E.GetName() == "고블린")
	{
		PrintDot(GoblinFrame1, 10);
	}
}





// 전투 메뉴 출력
void ShowBattleMenu(Player& P)
{
	cout << "1. 공격한다\n";
	cout << "2. " << P.GetSkillName() << "\n";
	cout << "3. 아이템 사용\n";
	cout << "4. 도망친다\n\n";
	cout << "선택 : ";
}

// 스테이터스 오픈
void ShowPlayerInfo(Player& P)
{
	cout << "====================================\n";
	cout << "           현재 능력치\n";
	cout << "====================================\n";

	cout << "이름         : " << P.GetName() << "\n";
	cout << "직업         : " << P.GetJobName() << "\n";

	cout << "레벨         : " << P.GetLevel() << "\n";
	cout << "경험치       : " << (int)P.GetEXP() << " / " << (int)P.GetMaxEXP() << "\n";
	cout << "스탯 포인트  : " << P.GetStatPoint() << "\n";

	cout << "HP           : " << P.GetHP() << " / " << P.GetMaxHP() << "\n";
	cout << "MP           : " << P.GetMP() << " / " << P.GetMaxMP() << "\n";

	cout << "공격력       : " << P.GetPower() << "\n";
	cout << "방어력       : " << P.GetDefence() << "\n";

	cout << "====================================\n";
}

void Item::PrintInfo() const
{
	cout << name << " / 가격: " << price << "G\n";
}

void ShowPotionMenu()
{
	cout << "=== 포션 제작소 ===\n";
	cout << "1. 전체 레시피 보기\n";
	cout << "2. 포션 이름으로 검색\n";
	cout << "3. 재료로 검색\n";
	cout << "4. 포션 제작\n";
	cout << "0. 돌아가기\n\n";
}