#include "AddBeltAction.h"

AddBeltAction::AddBeltAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}


void AddBeltAction::ReadActionParameters()
{
	// Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	// Read the startPos parameter
	pOut->PrintMessage("Click where to start the Belt");
	startBeltPos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	if (!(isParametersValid = GameObject::CellObjectValidation(pOut, startBeltPos)))
		return;

	// Read the endPos parameter
	pOut->PrintMessage("Click where to end the Belt");
	endBeltPos = pIn->GetCellClicked();

	if (startBeltPos.VCell() != endBeltPos.VCell() && startBeltPos.HCell() != endBeltPos.HCell()) {
		pOut->PrintMessage("Belt's start cell and end cell must allign vertically or horizontally, please try again");
		isParametersValid = false;
		return;
	}

	if ((pGrid->GetFlagCell()) && (pGrid->GetFlagCell()->GetCellPosition().GetCellNum() == endBeltPos.GetCellNum())) {
		int x, y;
		pOut->PrintMessage("Belt Can't end at a flag directly, please try again else where");
		isParametersValid = false;
		pIn->GetPointClicked(x, y);
	}
	// 5- Clear status bar
	pOut->ClearStatusBar();
}

void AddBeltAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		Belt* pBelt = new Belt(startBeltPos, endBeltPos);

		// 3-Add the belt object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pBelt))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again else where");
			//delete pBelt;
		}
		//DONE
	}
}

AddBeltAction::~AddBeltAction()
{
}
