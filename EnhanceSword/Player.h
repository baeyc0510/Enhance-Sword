#pragma once

class Player
{
public:
	Player();

	// 돈 관리
	long long GetMoney() const { return money; }
	void AddMoney(long long amount) { money += amount; }
	bool SpendMoney(long long amount);

	// 파괴 방지권 관리
	int GetProtectors() const { return protectors; }
	void AddProtectors(int count) { protectors += count; }
	bool UseProtectors(int count);

	// 초기화
	void Reset();

private:
	long long money;
	int protectors;
};
