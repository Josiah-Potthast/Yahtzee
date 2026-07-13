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
	int calcScore(Player* player, int category);
	void calcFinalScore(Player* player);
	void logScore(Player* player);
	vector<string> getScoreSheet(Player* player);
};

