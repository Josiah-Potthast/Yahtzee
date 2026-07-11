#include "Player.h"

Player::Player(int sizeOfHand) : Player(new Die[sizeOfHand], sizeOfHand)
{
}

Player::Player(Die* dieHand, int size) : handSize(size)
{
	dice = dieHand;
}

Player::~Player()
{
	delete[] dice;
	dice = nullptr;
}

Die* Player::getDie(int dieNum)
{
	return (dice + dieNum);
}

int Player::getHandSize() const
{
	return handSize;
}

int Player::getScore(int category) const
{
	return scores[category];
}

void Player::setScore(int category, int value)
{
	scores[category] = value;
}

void Player::rollDie(int dieNum)
{
	dice[dieNum].roll();
}

void Player::rollAllDice()
{
	for (int i = 0; i < handSize; i++)
		dice[i].roll();
}
