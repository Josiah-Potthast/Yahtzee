#pragma once
#include <vector>
#include "Die.h"
class ConsoleUI
{
private:
public:
	void displayDice(Die* dice, int size = 1);
	void displayText(string message);
	int getMenuChoice(vector<string> menu);
};

