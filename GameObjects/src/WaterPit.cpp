#include "WaterPit.h"

#include"player.h"

WaterPit::WaterPit(const CellPosition & waterPitPosition):GameObject(waterPitPosition)
{
}

Objectschoise WaterPit::GetType() const
{
	return water_pit;
}

void WaterPit::Draw(Output * pOut) const
{
	pOut->DrawWaterPit(position);
}

void WaterPit::Apply(Grid * pGrid, Player * pPlayer)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below

// 1- Print a message, make sure to edit this message according to which player wins "You drowned in a water pit. Player (0/1) wins !  Click to continue ..." and wait mouse click
	
	//pGrid->GetOutput()->PrintMessage("You drowned in a water pit.Player " + to_string( );//
	int x, y;
	pGrid->GetOutput()->PrintMessage("Oh No You have reached a Waterpit, You will lose max amount of health");
	pGrid->GetInput()->GetPointClicked(x, y);
	if (!(pPlayer->DamagePlayer(MaxPlayerHealth)))
		pGrid->GetOutput()->PrintMessage("Shield Broke to block 1 damage");
	pGrid->UpdateInterface();
	// 2- Apply the water pit's effect by setting the player's health which drowned to zero and ending the game//

	     
	//pGrid->SetEndGame(true);

	// 3- Update the players info which is displayed (check Grid class and decide which function to use)//
}



void WaterPit::Save(ofstream& OutFile) {
	OutFile << position.GetCellNum() << std::endl;

}
void WaterPit::Load(ifstream& Infile) {
	int cellNum, range;
	Infile >> cellNum >> range;
}

GameObject* WaterPit::Clone(CellPosition pos, GameObject* pObject)
{
	WaterPit* pWaterPit = new WaterPit(pos);
	return pWaterPit;
}

WaterPit::~WaterPit()
{
}
