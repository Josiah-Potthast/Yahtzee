#include "GameLogic.h"

GameLogic::GameLogic(int numPlayers) : GameLogic(new Player[numPlayers], numPlayers)
{
}

GameLogic::GameLogic(Player* group, int size) : playerCount(size)
{
	players = group;
}

GameLogic::~GameLogic()
{
	delete[] players;
	players = nullptr;
}

void GameLogic::takeTurn(Player* player)
{
	// use ConsoleUI to interact with player

	player->rollAllDice();

	console.displayDice(player->getDie(), player->getHandSize());

	vector<string> turnMenu = { "Re-roll all dice", "Re-roll select dice", "Log score (end turn)" };
	vector<string> diceMenu = { "Add die to re-roll", "Keep die" };
	vector<string> rerollMenu = { "Re-roll selected dice", "Choose dice again" };
	int choice;

	for (int i = 0; i < 2; i++) // two possible rolls after the initial one
	{
		choice = console.getMenuChoice(turnMenu);

		if (choice == 1) // re-roll all dice
		{
			player->rollAllDice();

			console.displayDice(player->getDie(), player->getHandSize());
		}
		else if (choice == 2) // re-roll select dice
		{
			do
			{
				console.displayText("Chose the dice to re-roll\n");
				string dieDescription;
				for (int i = 0; i < player->getHandSize(); i++)
				{
					dieDescription = "Die number " + to_string(i + 1) + " (a "
						+ to_string(player->getDie(i)->getFaceValue()) + ")\n";
					console.displayText(dieDescription);
					choice = console.getMenuChoice(diceMenu);
					if (choice == 1) // add die to re-roll
						inDiceCup[i] = true;
				}
				console.displayText("Re-roll?\n");
				choice = console.getMenuChoice(rerollMenu);

				if (choice == 2) // choose dice again
				{
					console.displayText("Emptying dice cup...");
					for (int i = 0; i < player->getHandSize(); i++)
						inDiceCup[i] = false;
				}
			} while (choice == 2); // choose dice again
			for (int i = 0; i < player->getHandSize(); i++)
			{
				if (inDiceCup[i])
				{
					player->getDie(i)->roll();
					inDiceCup[i] = false;
				}
			}

			console.displayDice(player->getDie(), player->getHandSize());
		}
		else if (choice == 3) // log score
		{
			break;
		}
	}
	score(player);
}

void GameLogic::playRound()
{
	for (int i = 0; i < playerCount; i++)
	{
		takeTurn(players + i);
	}
}

void GameLogic::playGame()
{

}

void GameLogic::score(Player* player)
{

}