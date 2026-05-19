// Tool.cpp

#include <iostream>

void ClearInputBuffer() // 입력 버퍼 비우기
{
	std::cin.clear();
	std::cin.ignore(1000, '\n');
}

void PauseGame(const std::string& Message) // 메시지 출력 후 Enter 대기 간단 사용
{
	std::cout << "\n" << Message;
	std::cin.get();
}