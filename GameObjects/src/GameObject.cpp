#include "GameObject.h"


GameObject::GameObject(const CellPosition& pos)
{
	position = pos; // Sets Position
}

CellPosition GameObject::GetPosition() const
{
	return position;
}


GameObject::~GameObject()
{
}

bool GameObject::CellObjectValidation(const Output* pOut, const CellPosition& cellPos)
{
	if (!cellPos.IsValidCell()) {
		pOut->PrintMessage("You're pointing outside the cells grid");
		return false;
	}
	else if (cellPos.GetCellNum() == 1) {
		pOut->PrintMessage("Can’t insert an object in the first cell");
		return false;
	}
	else if (cellPos.GetCellNum() == 55) {
		pOut->PrintMessage("Can’t insert an object in the last cell");
		return false;
	}
	else
		return true;
}