#pragma once

#include "Player.h"
#include "Inventory.h"
#include "EnhanceSystem.h"  // EnhanceSystem
#include "GameData.h"
#include "Scene.h"
#include <memory>
#include <map>

using namespace std;

class GameInstance
{
public:
	static GameInstance& Get()
	{
		static GameInstance instance;
		return instance;
	}

	// 초기화
	void Initialize();

	// 게임 실행
	void Run();

	Player& GetPlayer() { return player; }
	Inventory& GetInventory() { return inventory; }
	EnhanceSystem& GetEnhanceSystem() { return EnhanceSystem; }
	DataManager& GetDataManager() { return dataManager; }

private:
	GameInstance();

	// 인스턴스 복사 방지
	GameInstance(const GameInstance&) = delete;
	GameInstance& operator=(const GameInstance&) = delete;

	// 씬 생성
	void CreateScenes();

	// 씬 전환
	void ChangeScene(SceneType type);

	DataManager dataManager;
	Player player;
	Inventory inventory;
	EnhanceSystem EnhanceSystem;

	// 씬 관리
	map<SceneType, unique_ptr<SceneBase>> scenes;
	SceneBase* currentScene;
	bool isRunning;
};
