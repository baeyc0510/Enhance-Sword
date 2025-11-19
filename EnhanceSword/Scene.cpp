#include "Scene.h"
#include <iostream>
#include <limits>

using namespace std;

SceneBase::SceneBase(SceneType type, const string& title)
	: type(type), title(title)
{
}

void SceneBase::DisplayTitle() const
{
	cout << "\n=================== " << title << " ===================\n";
}

int SceneBase::GetMenuInput(int minOption, int maxOption) const
{
	int input = -1;
	while (true)
	{
		cout << "\n선택 (" << minOption << " ~ " << maxOption << "): ";

		if (!(cin >> input))
		{
			cout << "잘못된 입력입니다. 숫자를 입력해주세요.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 버퍼 비우기
			continue;
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 버퍼 비우기

		if (input >= minOption && input <= maxOption)
		{
			return input;
		}

		cout << "잘못된 입력입니다. " << minOption << "부터 " << maxOption << " 사이의 숫자를 입력해주세요.\n";
	}
}

void SceneBase::Pause() const
{
	cout << "\n계속하려면 Enter를 누르세요...";
	cin.get();
}
