#pragma once
#include "Die.h"
class Player
{
private:
	int scores[13] = { -1 }; // using -1 to differentiate between an empty box and a zero in a box
	// Category order:
	// ones, twos, threes, fours, fives, sixs, 
	// threeOfAKind, fourOfAKInd, fullHouse, 
	// smallStraight, largeStraight, yahtzee, chance;
	Die* dice;
	const int handSize;
public:
	Player(int sizeOfHand = 5);
	Player(Die* dieHand, int size);
	~Player();
	Die* getDie(int dieNum = 0); // starting from zero to avoid an off-by-one error
	int getHandSize() const;
	int getScore(int category) const;
	void setScore(int category, int value);
	void rollDie(int dieNum);
	void rollAllDice();
};

