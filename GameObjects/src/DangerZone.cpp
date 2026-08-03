#include "DangerZone.h"
#include"player.h"



DangerZone::DangerZone(const CellPosition & dangerZonePosition): GameObject(dangerZonePosition)
{
}

void DangerZone::Draw(Output * pOut) const
{
	pOut->DrawDangerZone(position);
}

void DangerZone::Apply(Grid * pGrid, Player * pPlayer)
{	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below

	int x, y;
	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Print a message "You have reached a danger zone. Click to continue ..." and wait mouse click
	pGrid->GetOutput()->PrintMessage("You have reached a danger zone you will get damged by 1");
	// 2- Apply the danger zone's effect by reducing the health of the player by 1 
	pGrid->GetInput()->GetPointClicked(x, y);
	if (!(pPlayer->DamagePlayer(1)))
		pGrid->GetOutput()->PrintMessage("The shield broke blocking 1 damage");

	// 3- Update the players info which is displayed (check Grid class and decide which function to use)
	pGrid->UpdateInterface();
}

void DangerZone::Save(ofstream& OutFile) {
	OutFile << position.GetCellNum() << std::endl;

}
void DangerZone::Load(ifstream& Infile) {
	int cellNum, range;
	Infile >> cellNum >> range;
}

GameObject * DangerZone::Clone(CellPosition pos, GameObject * pObject)
{
	DangerZone* pDangerZone = new DangerZone(pos);
	return pDangerZone;
}

DangerZone::~DangerZone()
{
}
