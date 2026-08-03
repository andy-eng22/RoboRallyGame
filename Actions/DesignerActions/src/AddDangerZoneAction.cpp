#include "AddDangerZoneAction.h"

AddDangerZoneAction::AddDangerZoneAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddDangerZoneAction::ReadActionParameters() {

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// 2- Read the DangerZonePos
	pOut->PrintMessage("Click where to place the Danger Zone ");
	dangerZonePos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	//check if cell position is valid
	if (!(isParametersValid = GameObject::CellObjectValidation(pOut, dangerZonePos)))
		return;
	// 3- Clear status bar
	pOut->ClearStatusBar();
}

void AddDangerZoneAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		DangerZone* pDangerZone = new DangerZone(dangerZonePos);

		// 3-Add the dagerZone object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pDangerZone))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again");
			//delete pDangerZone;
		}
		//DONE
	}
}

AddDangerZoneAction::~AddDangerZoneAction()
{
}
