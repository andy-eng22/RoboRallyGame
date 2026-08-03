#include "Cell.h"
#include "GameObject.h"
#include "Grid.h"
#include "Belt.h"
#include "WaterPit.h"
#include "DangerZone.h"
#include "Flag.h"
#include "Antenna.h"
#include "RotatingGear.h"
#include "Workshop.h"
#include "Player.h"
#include "Output.h"
Cell::Cell(const CellPosition & pos) : position(pos)
{
	// initializes the data members (position & pGameObject)
	pGameObject = NULL;
}

Cell::Cell(int v, int h) : position(v, h)
{
	// initializes the data members (position & pGameObject)
	pGameObject = NULL;
}


// ======= Setters and Getters Functions ======= 


CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetGameObject(GameObject * pGObj)
{
	if (pGameObject != NULL && pGObj != NULL) // already contains one
		return false; // do NOT add it and return false

	pGameObject = pGObj;
	return true;
}

GameObject * Cell::GetGameObject() const
{
	return pGameObject;
}


// ======= Drawing Functions ======= 

void Cell::DrawCellOrGameObject(Output* pOut) const
{
	if (pGameObject)
		if ((typeid(*pGameObject) != typeid(Belt)))
			pGameObject->Draw(pOut);// draw game object
}

void Cell::DrawBelt(Output* pOut) const
{
	if (pGameObject)
		if (typeid(*pGameObject) == typeid(Belt))
			pGameObject->Draw(pOut);
}