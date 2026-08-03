#include "AddWorkshopAction.h"

AddWorkshopAction::AddWorkshopAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddWorkshopAction::ReadActionParameters() {

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// 2- Read the workshopPos
	pOut->PrintMessage("Click where to place the Workshop ");
	workshopPos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	//check if cell position is valid
	if (!(isParametersValid = GameObject::CellObjectValidation(pOut, workshopPos)))
		return;
	// 3- Clear status bar
	pOut->ClearStatusBar();
}

void AddWorkshopAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		Workshop* pWorkshop = new Workshop(workshopPos);

		// 3-Add the Workshop object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pWorkshop))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again");
			//delete pWorkshop;
		}
		//DONE
	}
}

AddWorkshopAction::~AddWorkshopAction()
{
}
