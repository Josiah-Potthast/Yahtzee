// Josiah Potthast
// Module 2 lab: Yahtzee

#include <iostream>
#include "ConsoleUI.h"
#include "Die.h"
#include "GameLogic.h"
#include "Player.h"
using namespace std;

int main()
{
	GameLogic game(2);
	game.playGame();
}