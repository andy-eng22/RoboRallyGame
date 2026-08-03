#include "AddAntennaAction.h"

AddAntennaAction::AddAntennaAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddAntennaAction::ReadActionParameters() {

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	if (pGrid->GetAntennaCell()) {
		pGrid->GetOutput()->PrintMessage("There is already already a Antenna in the grid, You can't put more than one");
		return;
	}

	// 2- Read the AntennaPos
	pOut->PrintMessage("Click where to place the Antenna");
	antennaPos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	//check if cell position is valid
	if (!(isParametersValid = GameObject::CellObjectValidation(pOut, antennaPos)))
		return;
	// 3- Clear status bar
	pOut->ClearStatusBar();
}

void AddAntennaAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		Antenna* pAntenna = new Antenna(antennaPos);

		// 3-Add the antenna object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pAntenna))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again");
			//delete pAntenna;
		}
		//DONE
	}
}

AddAntennaAction::~AddAntennaAction()
{
}
