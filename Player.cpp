#include "Player.h"

Player::Player(int sizeOfHand) : Player(new Die[sizeOfHand], sizeOfHand)
{
}

Player::Player(Die* dieHand, int size) : handSize(size)
{
	dice = dieHand;
	for (int i = 0; i < 13; i++)
		scores[i] = -1; // using -1 to differentiate between an empty box and a zero in a box
	yahtzeeBonus = 0;
	grandTotal = 0;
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

int Player::getYahtzeeBonus() const
{
	return yahtzeeBonus;
}

int Player::getScore(int category) const
{
	return scores[category];
}

int Player::getGrandTotal() const
{
	return grandTotal;
}

void Player::addYahtzeeBonus()
{
	yahtzeeBonus += 100;
}

void Player::setScore(int category, int value)
{
	scores[category] = value;
}

void Player::setGrandTotal(int value)
{
	grandTotal = value;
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
