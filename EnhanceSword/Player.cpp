#include "Player.h"

Player::Player() : money(100000), protectors(10)
{
}

bool Player::SpendMoney(long long amount)
{
	if (money >= amount)
	{
		money -= amount;
		return true;
	}
	return false;
}

bool Player::UseProtectors(int count)
{
	if (protectors >= count)
	{
		protectors -= count;
		return true;
	}
	return false;
}

void Player::Reset()
{
	money = 100000;
	protectors = 10;
}
