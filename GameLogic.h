#pragma once
#include <string>
#include "ConsoleUI.h"
#include "Die.h"
#include "Player.h"
class GameLogic
{
private:
	ConsoleUI console;
	const int playerCount;
	Player* players;
	bool inDiceCup[5]{ false };
public:
	GameLogic(int numPlayers = 1);
	GameLogic(Player* group, int size);
	~GameLogic();
	void takeTurn(Player* player);
	void playRound();
	void playGame();
	void score(Player* player);
};

