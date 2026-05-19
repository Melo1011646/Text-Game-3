// Main.cpp

// Main.cpp

#include <iostream> // 이거 없으면 나 아무것도 못 함
#include <cstdlib> // system("cls");를 위해

#include "Player.h" // Player 클래스로 저장공간을 위해 가져와야 함

#include "Tool.h" // 도구
#include "Text.h" // 압축
#include "MainMenu.h" // CreateCharacter, SelectCharacter, DeleteCharacter ,ExitGame 와 같은 메인화면의 선택지 4개를 가져올 예정

using namespace std;

int main()
{
	// 우선 쓸 변수 만들고 초기화. 아마 예네는 프로그래 실행 동안 계속 스택 메모리에 있을 듯...?
	const int MAX_SLOT = 3; // 계산대로라면 여기 숫자 바꾸면 저장 슬롯 늘어남
	Player* SaveSlot[MAX_SLOT] = { nullptr }; // 일딴 nullptr로 플레이어 객체 주소 슬롯 만큼 비워두기, 나중에 여기에 플레이어 클래스의 버추얼로 생성한 직업 객체의 주소가 들어감
	bool SlotUsed[MAX_SLOT] = { false }; //사용 슬롯 판단기요
	int MainMenu; // Whil 안에 넣을까 고민했지만 그냥 밖에 두기로 결정...

	while (true) // 반복문 해야 돌아 올 수 있으니 While 사용
	{
		system("cls"); //일딴 지워야지 돌아오기 전에 뭐가 있을 지 알고...

		ShowMainMenu(); // 텍스트 압축

		if (!(cin >> MainMenu)) // 입력이 int 형으로 오지 않았다면... 이라는 가정. 어찌되었든 여기서 MainMenu 입력 받고 초기화
		{
			system("cls");
			ClearInputBuffer();
			PauseGame("숫자를 입력해주세요.");
			continue;
		}

		cin.ignore(1000, '\n'); // 정상 입력 후 남은 엔터 제거

		switch (MainMenu) // 위 if 빠져나온 int 형 일때 스위치로 케이스 4개와 디폴트 하나.
		{
		case 1:
			CreateCharacter(SaveSlot, SlotUsed, MAX_SLOT); // 선택지 1 캐릭터 생성 + 이후 게임 시작
			break;

		case 2:
			SelectCharacter(SaveSlot, SlotUsed, MAX_SLOT); // 선택지 2 저장 캐릭터로 + 게임 시작
			break;

		case 3:
			DeleteCharacter(SaveSlot, SlotUsed, MAX_SLOT); // 선택지 3 캐릭터 제거
			break;

		case 4:
			ExitGame(SaveSlot, MAX_SLOT); // 선택지 4 게임 종료와 힙 메모리 제거
			return 0; // 게임 꺼

		default:
			PauseGame("잘못된 선택입니다.\n"); // 엔터 눌러야 진행으로 1 ~ 4 이외의 숫자 인풋 예외 처리
			break;
		}
	}

	return 0; // 
}