#pragma once 

#include "UI_Info.h"
#include "CellPosition.h"

// Class forward declarations (their #include is in the .cpp file)
class Grid;
class Output;
class GameObject;
class Belt;
class WaterPit;
class Flag;
class Player;
class DangerZone;
class Cell
{
	const CellPosition position;	// the cell position (vCell and hCell) --> will not change after the Cell is constructed

	GameObject * pGameObject;       // a pointer to the GameObject existing in the Cell (if any)
	                                // if no GameObject in this Cell, pGameObject should be NULL

public:

	Cell(const CellPosition & pos); // A constructor initializes the cell position with the passed CellPosition
	Cell(int v, int h);		        // A constructor initializes the cell position with the passed vCell and hCell

	// ======= Setters and Getters Functions ======= 

	CellPosition GetCellPosition() const;   // A getter for the "position" data member
	
	bool SetGameObject(GameObject * pGObj);	// A setter for pGameObject of the cell
	                                        // It does NOT add the object and returns false if the cell already contains one
	GameObject * GetGameObject() const;     // A getter for pGameObject of the cell
	//TODO implement similar functions to check if a cell has a specific gameobject if needed
	// ======= Drawing Functions ======= 

	void Cell::DrawCellOrGameObject(Output* pOut) const;

	void DrawBelt(Output* pOut) const;
};

