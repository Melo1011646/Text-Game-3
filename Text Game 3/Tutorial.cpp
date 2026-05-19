//Tutorial.cpp

#include <iostream>
#include <cstdlib>

#include "Player.h"

#include "Text.h"
#include "Tutorial.h"
#include "Tool.h"


void Tutorial(Player& P)
{
	int HPPotion = 0;
	int MPPotion = 0;

	setPotion(5, &HPPotion, &MPPotion);

	bool isGameStart = false;
	int Choice;

	int OriginHP = P.GetStat(0);
	int OriginMP = P.GetStat(1);
	int OriginPower = P.GetStat(2);
	int OriginDefence = P.GetStat(3);

	while (!isGameStart)
	{
		system("cls");
		ShowTutorialMenu(HPPotion, MPPotion);

		if (!(std::cin >> Choice))
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		std::cin.ignore(1000, '\n');

		switch (Choice)
		{
		case 1:
			if (HPPotion <= 0)
			{
				PauseGame("HP 포션이 부족합니다.");
			}
			else
			{
				P.SetHP(P.GetHP() + 20);
				HPPotion--;
				PauseGame("HP를 20 회복했습니다.");
			}
			break;

		case 2:
			if (MPPotion <= 0)
			{
				PauseGame("MP 포션이 부족합니다.");
			}
			else
			{
				P.SetMP(P.GetMP() + 20);
				MPPotion--;
				PauseGame("MP를 20 회복했습니다.");
			}
			break;

		case 3:
			P.SetStat(2, P.GetStat(2) * 2);
			PauseGame("공격력이 2배가 되었습니다.");
			break;

		case 4:
			P.SetStat(3, P.GetStat(3) * 2);
			PauseGame("방어력이 2배가 되었습니다.");
			break;

		case 5:
			system("cls");
			std::cout << "===== 현재 능력치 =====\n";
			std::cout << "이름 : " << P.GetName() << "\n";
			std::cout << "직업 : " << P.GetJobName() << "\n";
			std::cout << "레벨 : " << P.GetLevel() << "\n";
			std::cout << "HP : " << P.GetMaxHP() << "\n";
			std::cout << "MP : " << P.GetMaxMP() << "\n";
			std::cout << "공격력 : " << P.GetPower() << "\n";
			std::cout << "방어력 : " << P.GetDefence() << "\n";
			PauseGame("계속하려면 Enter를 누르세요.");
			break;

		case 0:
			P.SetStat(0, OriginHP);
			P.SetStat(1, OriginMP);
			P.SetStat(2, OriginPower);
			P.SetStat(3, OriginDefence);

			system("cls");
			PauseGame("튜토리얼 종료\n게임을 시작합니다.");
			system("cls");

			PauseGame("모종의 이유로 변방의 지하 감옥에 수감되어 있던 당신.");
			PauseGame("최소한의 음식으로 지쳐가던 당신은 우연히 방의 쇠창살이 열려 있는 것을 확인했습니다.");
			system("cls");

			PauseGame("이건 기회입니다.");
			system("cls");

			PauseGame("※ 당신은 굶주려 HP와 MP가 상당히 소모된 상태입니다.");

			P.SetHP(1);
			P.SetMP(1);

			isGameStart = true;
			return;

		default:
			PauseGame("잘못된 선택입니다.");
			break;
		}
	}
}








void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
	*p_HPPotion = count;
	*p_MPPotion = count;
}