#pragma once

#include <string>
using namespace std;

// 씬 타입
enum class SceneType
{
	None,
	Title,
	Enhance,
	EnhanceFailed,
	Inventory,
	Shop,
	Craft,
	Exit
};

// 씬 기본 클래스
class SceneBase
{
public:
	virtual ~SceneBase() = default;
	// 씬 실행 후 다음 씬 반환
	virtual SceneType Run() = 0;

	SceneType GetType() const { return type; }

protected:
	SceneBase(SceneType type, const string& title);

	void DisplayTitle() const;
	int GetMenuInput(int minOption, int maxOption) const;
	void Pause() const;

	SceneType type;
	string title;
};
