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

// controls the rolling of the dice
// provides two options for re-rolling and a third to score early
void GameLogic::takeTurn(Player* player)
{
	player->rollAllDice();

	console.displayDice(player->getDie(), player->getHandSize());

	vector<string> turnMenu = { "Re-roll all dice", "Re-roll select dice", "Log score (end turn)" };
	vector<string> diceMenu = { "Add die to re-roll", "Keep die" };
	vector<string> rerollMenu = { "Re-roll selected dice", "Choose dice again" };
	int choice;

	for (int roll = 2; roll <= 3; roll++) // two possible rolls after the initial one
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
			break; // ends turn (the loop) early
		}
	}
	logScore(player);
}

// each round gives each player a turn, 
// displaying their current scores at the start of each
void GameLogic::playRound()
{
	for (int i = 0; i < playerCount; i++)
	{
		console.displayText("\nPlayer " + to_string(i + 1) + "'s turn\n\n");
		console.displayText("Current Score Sheet:\n");
		vector<string> sheet = getScoreSheet(players + i);
		for (int i = 0; i < 13; i++)
			console.displayText(sheet[i]);
		takeTurn(players + i);
	}
}

// plays 13 rounds, then displays the final scores for each player
// and declares a winner
void GameLogic::playGame()
{
	for (int round = 1; round <= 13; round++)
	{
		console.displayText("\nRound " + to_string(round));
		playRound();
	}

	int highestScore = 0, winningPlayer = 0;
	for (int i = 0; i < playerCount; i++)
	{
		console.displayText("\nFinal score sheet for player " + to_string(i + 1) + ":\n");
		calcFinalScore(players + i); // does the math and sends it to the console
		if (players[i].getGrandTotal() > highestScore)
		{
			highestScore = players[i].getGrandTotal();
			winningPlayer = i;
		}
	}
	console.displayText("\nPlayer "
		+ to_string(winningPlayer + 1)
		+ " wins with a score of "
		+ to_string(players[winningPlayer].getGrandTotal())
		+ "!\n");
}

// returns the potential score that a given player's dice
// would score in a given category
int GameLogic::calcScore(Player* player, int category)
{
	int tally[7] = { 0 };
	for (int i = 0; i < player->getHandSize(); i++)
		tally[player->getDie(i)->getFaceValue()]++;
	int longestStraight = 0, inARow = 0, ofAKind = tally[1];
	bool two = false, three = false;

	for (int i = 1; i <= 6; i++)
	{
		if (tally[i] > ofAKind)
			ofAKind = tally[i];

		if (tally[i] != 0)
			inARow++;
		else
			inARow = 0;
		if (inARow > longestStraight)
			longestStraight = inARow;

		if (tally[i] == 2)
			two = true;
		else if (tally[i] == 3)
			three = true;
	}

	// to account for joker rules
	bool joker = false;
	if (player->getScore(11) == 50 && ofAKind >= 5) 
	{
		joker = true;
		player->addYahtzeeBonus();
	}

	int tempScore = 0;

	switch (category)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5: // score categories one through six
		for (int i = 0; i < player->getHandSize(); i++)
		{
			if (player->getDie(i)->getFaceValue() == category + 1)
				tempScore += player->getDie(i)->getFaceValue();
		}
		return tempScore;
		break;
	case 7: // four of a kind
		if (ofAKind < 4)
			return 0; // if you do not have four of a kind, otherwise score as chance does
	case 6: // three of a kind
		if (ofAKind < 3)
			return 0; // if you do not have three of a kind, otherwise score as chance does
	case 12: // chance
		for (int i = 0; i < player->getHandSize(); i++)
			tempScore += player->getDie(i)->getFaceValue();
		return tempScore;
		break;
	case 8: // full house
		if ((two && three) || joker)
			return 25;
		break;
	case 9: // small straight
		if ((longestStraight >= 4) || joker)
			return 30;
		break;
	case 10: // large straight
		if ((longestStraight >= 5) || joker)
			return 40;
		break;
	case 11: // yahtzee
		if (ofAKind >= 5)
			return 50;
		break;
	default: 
		return 0;
	}
	return 0;
}

// builds a final score sheet for a given player and sends it to the console
void GameLogic::calcFinalScore(Player* player)
{
	int upperTotal = 0;
	int lowerTotal = 0;

	vector<string> scoreSheet = 
	{ "  Aces", "  Twos", "  Threes", "  Fours", "  Fives", "  Sixes",
		"  Total Score", "  Bonus", "  Total", 
		"  Three of a Kind", "  Four of a Kind", "  Full House",
		"  Short Straight", "  Long Straight", "  YAHTZEE", "  Chance",
		"  YAHTZEE BONUS", "  Lower Total", "  Upper Total", "  Grand Total"};

	for (int i = 0; i <= 5; i++) // aces through sixes
	{
		upperTotal += player->getScore(i);
		scoreSheet[i] += " [" + to_string(player->getScore(i)) + "]\n";
	}
	scoreSheet[6] += " [" + to_string(upperTotal) + "]\n"; // upper total before bonus
	if (upperTotal >= 63)
	{
		scoreSheet[7] += " [35]\n"; // bonus if earned
		upperTotal += 35;
	}
	else
		scoreSheet[7] += " [0]\n"; // bonus if not earned
	scoreSheet[8] += " [" + to_string(upperTotal) + "]\n"; // upper total after bonus

	for (int i = 9; i <= 15; i++) // three of a kind through chance
	{
		lowerTotal += player->getScore(i - 3);
		scoreSheet[i] += " [" + to_string(player->getScore(i - 3)) + "]\n";
	}
	scoreSheet[16] += " [" + to_string(player->getYahtzeeBonus()) + "]\n"; // yahtzee bonus
	lowerTotal += player->getYahtzeeBonus();

	scoreSheet[17] += " [" + to_string(lowerTotal) + "]\n"; // lower total
	scoreSheet[18] += " [" + to_string(upperTotal) + "]\n"; // upper total
	scoreSheet[19] += " [" + to_string(lowerTotal + upperTotal) + "]\n"; // grand total
	player->setGrandTotal(lowerTotal + upperTotal);

	for (int i = 0; i < scoreSheet.size(); i++)
		console.displayText(scoreSheet[i]);
}

// displays current scores, potential scores of a roll, 
// and logs the player's choice of where to score
void GameLogic::logScore(Player* player)
{
	vector<string> scoreMenu = 
	{ "Aces", "Twos", "Threes", "Fours", "Fives", "Sixes",
		"Three of a Kind", "Four of a Kind", "Full House", 
		"Short Straight", "Long Straight", "YAHTZEE", "Chance" };

	for (int i = 0; i < 13; i++)
	{
		if (player->getScore(i) != -1)
			scoreMenu[i] += " [" + to_string(player->getScore(i)) + "]";
		else
		{
			scoreMenu[i] += " [empty]";
			scoreMenu[i] += " <-(" + to_string(calcScore(player, i)) + ")";
		}
	}

	bool slotFilled = false;
	int choice;
	do
	{
		choice = console.getMenuChoice(scoreMenu);
		if (player->getScore(choice - 1) == -1) // if the slot is empty
		{
			player->setScore(choice - 1, calcScore(player, choice - 1));
			slotFilled = true;
		}
		else
			console.displayText("Slot already filled. Please chose another.\n");
	} while (!slotFilled);
}

// builds and returns the current score sheet of a given player
vector<string> GameLogic::getScoreSheet(Player* player)
{
	vector<string> scoreSheet =
	{ "Aces", "Twos", "Threes", "Fours", "Fives", "Sixes",
		"Three of a Kind", "Four of a Kind", "Full House",
		"Short Straight", "Long Straight", "YAHTZEE", "Chance" };

	for (int i = 0; i < 13; i++)
	{
		if (player->getScore(i) != -1)
			scoreSheet[i] += " [" + to_string(player->getScore(i)) + "]\n";
		else
			scoreSheet[i] += " [empty]\n";
	}

	return scoreSheet;
}