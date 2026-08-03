#include "RotatingGear.h"
#include "player.h"



RotatingGear::RotatingGear(const CellPosition & gearposition,bool clockwise) : GameObject(gearposition)
{
	isClockWise = clockwise;
}



void RotatingGear::Draw(Output* pOut) const
{
	pOut->DrawRotatingGear(position, isClockWise);
}

void RotatingGear::Apply(Grid* pGrid, Player* pPlayer)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- Print a message and change the message according to direction of rotation "You have reached a rotating gear, you will rotate (clockwise/ anti-clockwise) Click to continue ..." and wait mouse click

	pGrid->GetOutput()->PrintMessage("You have reached a rotating gear, you will rotate");
	int x, y;
	pGrid->GetInput()->GetPointClicked(x, y);
	//2- Apply the roating gear's effect by rotating the player according to the direction
	pPlayer->RotateDirection(isClockWise);
	pGrid->UpdatePlayerCell(pPlayer, pPlayer->GetCell()->GetCellPosition());
}


bool RotatingGear::GetIsClockWise() const
{
	return isClockWise;
}

void RotatingGear::Save(ofstream& OutFile) {
	OutFile << position.GetCellNum() << std::endl;
	OutFile << isClockWise << std::endl;
}
void RotatingGear::Load(ifstream& Infile) {
	int cellNum, range;
	Infile >> cellNum >> range;
}

GameObject* RotatingGear::Clone(CellPosition pos, GameObject * pObject)
{
	RotatingGear* pOldRotatingGear = dynamic_cast<RotatingGear*>(pObject);

	RotatingGear * pRotatingGear = new RotatingGear(pos, pOldRotatingGear->GetIsClockWise());
	return pRotatingGear;
}

RotatingGear::~RotatingGear()
{
}
