#include "GameInstance.h"
#include <ctime>
#include <cstdlib>

int main()
{
	// 랜덤 시드 초기화
	srand(static_cast<unsigned int>(time(nullptr)));

	// 게임 초기화 및 실행
	GameInstance::Get().Initialize();
	GameInstance::Get().Run();

	return 0;
}