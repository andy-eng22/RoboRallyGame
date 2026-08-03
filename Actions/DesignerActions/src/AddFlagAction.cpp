#include "AddFlagAction.h"

AddFlagAction::AddFlagAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddFlagAction::ReadActionParameters() {

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();


	if (pGrid->GetFlagCell()) {
		pGrid->GetOutput()->PrintMessage("There is already already a Flag in the grid, You can't put more than one");
		return;
	}

	// 2- Read the FlagPos
	pOut->PrintMessage("Click where to place the Flag");
	flagPos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	//check if cell position is valid
	isParametersValid = GameObject::CellObjectValidation(pOut, flagPos);
	// 3- Clear status bar
	pOut->ClearStatusBar();
}

void AddFlagAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		Flag* pFlag = new Flag(flagPos);

		// 3-Add the flag object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pFlag))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again");
			//delete pFlag;
		}
		//DONE
	}
}

AddFlagAction::~AddFlagAction()
{
}
