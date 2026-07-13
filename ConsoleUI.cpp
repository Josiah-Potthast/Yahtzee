#include "ConsoleUI.h"

// displays ASCII art of a hand of dice
// only works with values 1-6
void ConsoleUI::displayDice(Die* dice, int size)
{
	cout << endl;
	for (int row = 1; row <= 7; row++)
	{
		for (int i = 0; i < size; i++)
		{
			int num = dice[i].getFaceValue();
			if (row == 1 || row == 7)
				cout << "-------------\t\t";
			else if ((row == 2 || row == 6) && num > 3)
				cout << "| O       O |\t\t";
			else if (row == 2 && num > 1)
				cout << "| O         |\t\t";
			else if (row == 6 && num > 1)
				cout << "|         O |\t\t";
			else if (row == 2 || row == 6)
				cout << "|           |\t\t";
			else if (row == 3 || row == 5)
				cout << "|           |\t\t";
			else if (row == 4 && num == 6)
				cout << "| O       O |\t\t";
			else if (row == 4 && (num == 1 || num == 3 || num == 5))
				cout << "|     O     |\t\t";
			else if (row == 4)
				cout << "|           |\t\t";
			else
				cout << "Error displaying dice\n";
		}
		cout << endl;
	}
	cout << endl;
}

void ConsoleUI::displayText(string message)
{
	cout << message;
}

// takes in a vector of options and validates it's return value
// to be an int between 1 and the number of elements in the vector
int ConsoleUI::getMenuChoice(vector<string> menu)
{
	for (int i = 0; i < menu.size(); i++)
	{
		cout << i + 1 << ". " << menu[i] << endl;
	}
	
	int choice;
	cout << "Choice: ";
	cin >> choice;

	while (choice < 1 || choice > menu.size())
	{
		if (cin.fail())
		{
			cin.clear();
			cin.ignore(100, '\n');
		}

		cout << "That is not a valid choice. Please enter a number between 1 and "
			<< menu.size() << endl;
		cout << "Choice: ";
		cin >> choice;
	}

	return choice;
}