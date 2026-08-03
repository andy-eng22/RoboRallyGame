#pragma once
#include "DEFS.h"
#include "Cell.h"
#include "SelectedCommands.h"
#include "Flag.h"
#include "Antenna.h"

#define MaxPlayerHealth		10

class Player
{
	Cell* pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	const string playerName;
	// player number does NOT change after construction (const.)

	int stepCount;		   // step count which is the same as his cellNum: from 1 to NumVerticalCells*NumHorizontalCells
	Direction currDirection; // Current Direction of the player
	int health;				// Player's current health points

	// owned equipments
	// carried consumables
	// carried laser type (default, double laser)
	// isHacked (to indicate whether the player is blocked to play the round, as a result of the opponent using a hacking device)

	SelectedCommands moveCommands;
	bool extendedMemory;
	int ownedToolKits;
	int ownedHackDevices;
	bool doubleLaser;
	bool shield;
	bool roundFinishedOrHacked;


public:

	Player(Cell* pCell, int playerNum, string playerName); // Constructor making any needed initializations

	// ====== Setters and Getters ======

	void SetCell(Cell* cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell

	void SetHealth(int h);			// A setter for the health points
	int GetHealth();				// A getter for the health points
	bool HealPlayer();
	bool DamagePlayer(int damage);


	///TODO: You can add setters and getters for data members here (if needed)

	void RotateDirection(bool ClockWise);
	Direction GetDirection() const;

	void BuyToolKit(void);
	bool UseToolKit(void);

	void BuyHackDevice(void);
	bool UseHackDevice(void);

	bool BuyDoubleLaser(void);
	bool UseDoubleLaser(void);

	bool BuyExtendedMemory(void);
	bool IfExtendedMemory(void);

	bool BuyShield(void);

	void FinishPlayingRound(void);
	bool GetRoundIfFinished(void) const;
	void ResetRound(void);

	void GetAllSelectedCommands(Command selecComm[]) const;

	bool SelectOrDeselectCommand(Command selecComm, int index);

	int GetPlayerNumber() const;
	string GetPlayerName() const;

	// ====== Drawing Functions ======

	void Draw(Output* pOut) const;			// Draws the Player's Triangle on its current cell

	void ClearDrawing(Output* pOut) const;	// Clears the Player's Triangle from its current cell

	// ====== Game Functions ======

	void Move(Grid* pGrid);	// Moves the Player with the passed move command
	// and Applies the Game Object's effect (if any) of the end reached cell 
	// for example, if the end cell contains a belt, take it

	void AppendPlayerInfo(string& playersInfo) const; // Appends player's info to the input string, 
	// for example: P0(Direction, health)

};

