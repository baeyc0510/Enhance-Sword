#pragma once

#include "Scene.h"

class GameInstance;

// 타이틀 씬
class TitleScene : public SceneBase
{
public:
	TitleScene();
	SceneType Run() override;
};

// 강화 씬
class EnhanceScene : public SceneBase
{
public:
	EnhanceScene();
	SceneType Run() override;

private:
	void DisplayStatus();
};

// 강화 실패 씬
class EnhanceFailedScene : public SceneBase
{
public:
	EnhanceFailedScene();
	SceneType Run() override;

private:
	void DisplayFailInfo();
};

// 인벤토리 씬
class InventoryScene : public SceneBase
{
public:
	InventoryScene();
	SceneType Run() override;

private:
	void DisplayInventory();
};

// 상점 씬
class ShopScene : public SceneBase
{
public:
	ShopScene();
	SceneType Run() override;
};

// 조합소 씬
class CraftScene : public SceneBase
{
public:
	CraftScene();
	SceneType Run() override;

private:
	void DisplayRecipes();
};
