#include "Flag.h"
int Flag::flagCount = 0;

Flag::Flag(const CellPosition & flagposition) : GameObject(flagposition)
{
	flagCount++;
}

void Flag::Draw(Output* pOut) const
{
	pOut->DrawFlag(position);
}


int Flag::GetFlagCount() {
	return flagCount;
}

Objectschoise Flag::GetType() const
{
	return flag;
}



void Flag::Apply(Grid* pGrid, Player* pPlayer)
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below

		// == Here are some guideline steps (numbered below) to implement this function ==
		// 1- Print a message "You have reached a flag. Click to continue ..." and wait mouse click

	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- Print a message "You have reached a flag. Click to continue ..." and wait mouse click
	pGrid->GetOutput()->PrintMessage("Congrats You have reached the flag");
	int x, y;
	pGrid->GetInput()->GetPointClicked(x, y);
	// 2- Apply the flag's effect by ending the game
	pGrid->SetEndGame(true);
	//    Review the "pGrid" functions and decide which function can be used for that

}

void Flag::Save(ofstream& OutFile) {
	OutFile << position.GetCellNum() << std::endl;

}
void Flag::Load(ifstream& Infile) {
	int cellNum, range;
	Infile >> cellNum >> range;
}

GameObject* Flag::Clone(CellPosition pos, GameObject* pObject)
{
	Flag* pFlag = new Flag(pos);
	return pFlag;
}

Flag::~Flag()
{
	flagCount--;
}