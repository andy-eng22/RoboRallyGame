#include "Workshop.h"
#include "Player.h"



Workshop::Workshop(const CellPosition & workshopPosition):GameObject( workshopPosition)
{

}

void Workshop::Draw(Output * pOut) const
{
	pOut->DrawWorkshop(position);
}

void Workshop::Apply(Grid * pGrid, Player * pPlayer)
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below

// 1- Print a message, make sure to edit this message according to which player wins "You drowned in a water pit. Player (0/1) wins !  Click to continue ..." and wait mouse click

	//pGrid->GetOutput()->PrintMessage("You drowned in a water pit.Player " + to_string( );//
	int x, y;
	pGrid->GetOutput()->PrintMessage("You stepped in a workshop buy something and stop or continue executing your commands");
	pGrid->GetInput()->GetPointClicked(x, y);

	pPlayer = pGrid->GetCurrentPlayer();
	askAgain:
	// 2- Apply the water pit's effect by setting the player's health which drowned to zero and ending the game//
	pGrid->GetOutput()->PrintMessage("Write: 0: reboot & repair, 1: buy toolkit, 2: buy hack device, 3: buy double Laser, 4: buy extended memory, 5: buy a shield, 6: keep walking");
	int choice = pGrid->GetInput()->GetInteger(pGrid->GetOutput());
	switch(choice)
	{
	case 0:
		pPlayer->SetHealth(10);
		break;
	case 1:
		pPlayer->BuyToolKit();
		break;
	case 2:
		pPlayer->BuyHackDevice();
		break;
	case 3:
		if (!(pPlayer->BuyDoubleLaser())) {
			pGrid->GetOutput()->PrintMessage("You already own a double laser");
			pGrid->GetInput()->GetPointClicked(x, y);
			goto askAgain;
		}
		break;
	case 4:
		if (!(pPlayer->BuyExtendedMemory())) {
			pGrid->GetOutput()->PrintMessage("You already own an extended memory");
			pGrid->GetInput()->GetPointClicked(x, y);
			goto askAgain;
		}
		break;
	case 5:
		if (!(pPlayer->BuyShield())) {
			pGrid->GetOutput()->PrintMessage("You already own an extended memory");
			pGrid->GetInput()->GetPointClicked(x, y);
			goto askAgain;
		}
		break;
	case 6:
		return;
	}
	pPlayer->FinishPlayingRound();
	// 3- Update the players info which is displayed (check Grid class and decide which function to use)//
	//pGrid->UpdateInterface();
}


void Workshop::Save(ofstream& OutFile) {
	OutFile << position.GetCellNum() << endl;

}
void Workshop::Load(ifstream& Infile) {
	int cellNum, range;
	Infile >> cellNum >> range;
}

GameObject* Workshop::Clone(CellPosition pos, GameObject* pObject)
{
	Workshop* pWorkshop = new Workshop(pos);
	return pWorkshop;
}

Workshop::~Workshop()
{
}
