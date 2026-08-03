#include "AddWaterPitAction.h"

AddWaterPitAction::AddWaterPitAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddWaterPitAction::ReadActionParameters() {

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// 2- Read the WaterPitPos
	pOut->PrintMessage("Click where to place the Water Pit ");
	waterPitPos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	//check if cell position is valid
	if (!(isParametersValid = GameObject::CellObjectValidation(pOut, waterPitPos)))
		return;
	// 3- Clear status bar
	pOut->ClearStatusBar();
}

void AddWaterPitAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		WaterPit* pWaterPit = new WaterPit(waterPitPos);

		// 3-Add the waterPit object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pWaterPit))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again");
			//delete pWaterPit;
		}
		//DONE
	}
}

AddWaterPitAction::~AddWaterPitAction()
{
}
