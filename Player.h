#pragma once
#include "Die.h"
class Player
{
private:
	int scores[13];
	// Category order:
	// aces(ones), twos, threes, fours, fives, sixs, 
	// threeOfAKind, fourOfAKInd, fullHouse, 
	// smallStraight, largeStraight, yahtzee, chance;
	int yahtzeeBonus;
	int grandTotal;
	Die* dice;
	const int handSize;
public:
	Player(int sizeOfHand = 5);
	Player(Die* dieHand, int size);
	~Player();
	Die* getDie(int dieNum = 0); // starting from zero to avoid an off-by-one error
	int getHandSize() const;
	int getYahtzeeBonus() const;
	int getScore(int category) const;
	int getGrandTotal() const;
	void addYahtzeeBonus();
	void setScore(int category, int value);
	void setGrandTotal(int value);
	void rollDie(int dieNum);
	void rollAllDice();
};

