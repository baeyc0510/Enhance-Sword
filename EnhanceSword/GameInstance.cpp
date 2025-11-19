#include "GameInstance.h"
#include "Scenes.h"
#include "GameData.h"
#include <iostream>
#include <windows.h>

using namespace std;

GameInstance::GameInstance() : currentScene(nullptr), isRunning(false)
{
}

void GameInstance::Initialize()
{
	dataManager = make_unique<DataManager>();
	player = make_unique<Player>();
	inventory = make_unique<Inventory>();
	enhanceSystem = make_unique<EnhanceSystem>();

	// 데이터 초기화
	GetDataManager().Initialize();
	// 씬 생성
	CreateScenes();
	// 시작 씬 설정 (타이틀 씬)
	ChangeScene(SceneType::Title);

	isRunning = true;
}

void GameInstance::CreateScenes()
{
	scenes[SceneType::Title] = make_unique<TitleScene>();
	scenes[SceneType::Enhance] = make_unique<EnhanceScene>();
	scenes[SceneType::EnhanceFailed] = make_unique<EnhanceFailedScene>();
	scenes[SceneType::Inventory] = make_unique<InventoryScene>();
	scenes[SceneType::Shop] = make_unique<ShopScene>();
	scenes[SceneType::Craft] = make_unique<CraftScene>();
}

void GameInstance::ChangeScene(SceneType type)
{
	if (type == SceneType::Exit || type == SceneType::None)
	{
		currentScene = nullptr;
		isRunning = false;
		return;
	}

	// 씬 목록에서 Type에 맞는 씬을 찾아 현재 씬으로 설정
	if (scenes.count(type))
	{
		currentScene = scenes[ type ].get();
	}
	else
	{
		// cout << "씬을 찾을 수 없음. CreateScenes()에서 등록할 것.\n";
		isRunning = false;
	}
}

void GameInstance::Run()
{
	// 게임 시작
	while (isRunning && currentScene != nullptr)
	{
		SceneType nextScene = currentScene->Run();
		system("cls");
		ChangeScene(nextScene);
	}

	// 게임 종료
	cout << "\n게임이 종료되었습니다!\n";
}
