// Josiah Potthast
// Module 2 lab: Yahtzee

#include <iostream>
#include "ConsoleUI.h"
#include "Die.h"
#include "GameLogic.h"
#include "Player.h"
using namespace std;

void playYahtzee();

int main()
{
	playYahtzee();
}

void playYahtzee()
{
	ConsoleUI console;
	vector<string> modeMenu =
	{ "Single Player", "Two Player", "Three Player",
		"Four Player", "Five Player", "Six Player" };
	vector<string> repeteMenu = { "Yes", "No" };
	int choice = 2;

	do
	{
		console.displayText("Please select a game mode:\n");
		GameLogic game(console.getMenuChoice(modeMenu));
		game.playGame();
		console.displayText("Would you like to play again?\n");
		choice = console.getMenuChoice(repeteMenu);
	} while (choice == 1);
	console.displayText("Thank you for playing!\n");
}