#include "Die.h"
#include <iostream>
#include <string>
using namespace std;

Die::Die(int sides) : numberOfSides(sides)
{
	static bool seeded = false; // makes sure to only seed the generator once
	if (!seeded)
	{
		srand(time(0));
		seeded = true;
	}
	roll();
}

int Die::getNumberOfSides() const
{
	return numberOfSides;
}

int Die::getFaceValue() const
{
	return faceValue;
}

void Die::setFaceValue(int value)
{
	if (value < numberOfSides && value > 0)
		faceValue = value;
}

void Die::roll()
{
	faceValue = rand() % numberOfSides + 1;
}