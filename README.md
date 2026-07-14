# Yahtzee
An object-oriented, console based simulation of the dice game Yahtzee written as an assignment for a Computer Science II class to learn about classes and objects. The game features most of the rules of Yahtzee, according to Hasbro, including options to roll any or all of the dice, rolling up to three times each turn, the thirteen categories of scoring, and joker rules for additional Yahtzee rolls beyond the first.
Supports local multiplayer and sequential games.

## How to Play
To begin, run the program and select the number of players. Choices are made by inputing a numbers corresponding to an options on a menus. Each player will take one turn each round, with a total of thirteen round in each game.
### Taking a Turn
At the beginning of each turn, the current player's score sheet is displayed and all five dice are rolled. The player can chose to re-roll all dice, re-roll some of the dice, or score immediately. After re-rolling twice, the game moves on to scoring automatically.
### Scoring
Every turn, a player must score in one of the thirteen categories. Each category determines how many points a particular hand of dice would score in it. The scoring for each is as follows:
* Aces: Total the pips on the dice showing 1 (e.g. 1,3,5,3,1 would score 2 points)
* Twos: Total the pips on the dice showing 2 (e.g. 4,6,2,2,2 would score 6 points)
* Threes: Total the pips on the dice showing 3 (e.g. 2,3,3,5,3 would score 9 points)
* Fours: Total the pips on the dice showing 4 (e.g. 4,4,4,1,4 would score 16 points)
* Fives: Total the pips on the dice showing 5 (e.g. 5,2,3,6,5 would score 10 points)
* Sixes: Total the pips on the dice showing 6 (e.g. 4,1,5,6,6 would score 12 points)
* Three of a Kind: Total the pips on the dice showing if three match (e.g. 2,2,2,5,1 would score 12 points)
* Four of a Kind: Total the pips on the dice showing if four match (e.g. 3,5,1,4,4 would score 0 points)
* Full House: Scores 25 points if three show one number and two show another (e.g. 3,3,3,1,1 would score 25 points)
* Small Straight: Scores 30 points if four or more dice are sequential (e.g. 5,3,4,2,3 would score 30 points)
* Large Straight: Scores 40 points if all five dice are sequential (e.g. 2,3,1,5,4 would score 40 points)
* Yahtzee: Scores 50 points if all five dice show the same number (e.g. 1,1,1,1,1 would score 50 points)
* Chance: Total the pips on all dice (e.g. 3,5,6,3,5 would score 22 points)
* More details on scoring, and playing in general can be found [here](https://www.hasbro.com/common/instruct/yahtzee.pdf)
### Ending the Game
After all players have filled all thirteen categories with a score or a zero, the program will total all total all category scores, add bonuses, and produce a grand total for each player. The player with the highest grand total wins. At this point a menu will ask if another game shold be started, allowing you to play again immediately, or end the program here.
  
## Instructions for Running Through Command Prompt
1. Open Developer Command Prompt for VS
2. Navigate to the Yahtzee folder containing the solution using **cd**
3. Use **cl /EHsc "Yahtzee.cpp" "ConsoleUI.cpp" "Die.cpp" "GameLogic.cpp" "Player.cpp"** to compile the code
4. Use **Yahtzee.exe** to run the executable file
