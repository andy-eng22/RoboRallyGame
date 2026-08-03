#include "Belt.h"
#include "Player.h"


Belt::Belt(const CellPosition & startCellPos, const CellPosition & endCellPos) : GameObject(startCellPos)
{
	this->endCellPos = endCellPos;

	///TODO: Do the needed validation
}


void Belt::Draw(Output* pOut) const
{
	pOut->DrawBelt(position, endCellPos);
}

void Belt::Apply(Grid* pGrid, Player* pPlayer)
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	int x, y;
// 1- Print a message "You have reached a belt. Click to continue ..." and wait mouse click
	pGrid->GetOutput()->PrintMessage("You have reached a belt. click to continue ...");
	pGrid->GetInput()->GetPointClicked(x, y);
	// 2- Apply the belt's effect by moving the player to the endCellPos
	pGrid->UpdatePlayerCell(pPlayer, *(new CellPosition(endCellPos.GetCellNum())));
	//    Review the "pGrid" functions and decide which function can be used for that
	GameObject* pGameObject = pPlayer->GetCell()->GetGameObject();
	if (pGameObject)
		if (typeid(*pGameObject) != typeid(Antenna)) {
			pGameObject->Apply(pGrid, pPlayer);
		}
	pGrid->UpdateInterface();
}

void Belt::Save(ofstream& OutFile) {
	OutFile << position.GetCellNum() << std::endl;
	OutFile << endCellPos.GetCellNum() << std::endl;
}
void Belt::Load(ifstream& Infile) {
	int cellNum, range;
	Infile >> cellNum >> range;
}

GameObject* Belt::Clone(CellPosition startPos, GameObject * pObject)
{
	Belt* pOldBelt = dynamic_cast<Belt*>(pObject);
	int vDiff = pOldBelt->GetEndPosition().VCell() - pOldBelt->GetPosition().VCell();
	int hDiff = pOldBelt->GetEndPosition().HCell() - pOldBelt->GetPosition().HCell();
	CellPosition endPos(startPos.VCell() + vDiff, startPos.HCell() + hDiff);
	Belt* pBelt = new Belt(startPos, endPos);
	return pBelt;
}

CellPosition Belt::GetEndPosition() const
{
	return endCellPos;
}


Belt::~Belt()
{
}
