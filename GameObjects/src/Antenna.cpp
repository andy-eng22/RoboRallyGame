#include "Antenna.h"
#include "Player.h"
#include <math.h>
int Antenna::antennaCount = 0;

Antenna::Antenna(const CellPosition & antennaPosition):GameObject(antennaPosition)
{
	antennaCount++;
}


void Antenna::Draw(Output * pOut) const
{
	pOut->DrawAntenna(position);
}

int Antenna::GetAntennaCount() {
	return antennaCount;
}



void Antenna::Apply(Grid * pGrid, Player * pPlayer)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below

// 1- Print a message "the antenna will decide the turn of players. Click to continue ..." and wait mouse click( done)
	pGrid->GetOutput()->PrintMessage("the antenna will decide the player begining this round. Click to continue ...");
	int x, y;
	pGrid->GetInput()->GetPointClicked(x, y);
	// 2- Apply the antenna effect by following these notes, check grid class and decide which function to use
	//The antenna determines the turn order for players.
	int playersCount = pGrid->GetPlayersCount();
	double vDiff1, hDiff1, dist1, vDiff2, hDiff2, dist2;
	vDiff1 = pPlayer->GetCell()->GetCellPosition().VCell() - position.VCell();
	hDiff1 = pPlayer->GetCell()->GetCellPosition().HCell() - position.HCell();
	dist1 = sqrt(pow(vDiff1, 2) + pow(hDiff1, 2));
	for (int i= 1; i < playersCount; i++) {
		pGrid->AdvanceCurrentPlayer();
		vDiff2 = pGrid->GetCurrentPlayer()->GetCell()->GetCellPosition().VCell() - position.VCell();
		hDiff2 = pGrid->GetCurrentPlayer()->GetCell()->GetCellPosition().HCell() - position.HCell();
		dist2 = sqrt(pow(vDiff2, 2) + pow(hDiff2, 2));
		if (dist2 < dist1) {
			pGrid->ReorderPlayersTurns();
			dist1 = dist2;
		}
	}
	pGrid->AdvanceCurrentPlayer();
	//The distance of each player from the antenna determines his turn order in each rount.
	//Player with the minimum distance[ from the antenna will have the first turn in that round.
	//If there is a tie, player number will break it, for example if player 1 & 2 are in the same cell and they have the same distance from the antenna, player 1 will play first in that round.
	// 3- After deciding the turn of player Print a message indicating which player will play first example: "Player 1 will play first"
	
	
	//pGrid->GetOutput()->PrintMessage("Player" + to_string(pPlayer-> );
}
 void Antenna :: Save(ofstream& OutFile) {
	 OutFile << position.GetCellNum() << std::endl;

 }
 void Antenna::Load(ifstream& Infile) {
	 int cellNum, range;
	 Infile >> cellNum >> range;
 }

 GameObject* Antenna::Clone(CellPosition pos, GameObject* pObject)
 {
	 Antenna* pAntenna = new Antenna(pos);
	 return pAntenna;
 }

Antenna::~Antenna()
{
	antennaCount--;
}
