#include "AddRotatingGearAction.h"

AddRotatingGearAction::AddRotatingGearAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddRotatingGearAction::ReadActionParameters() {

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// 2- Read the RotatingGearPos
	pOut->PrintMessage("Click where to place the Water Pit ");
	rotatingGearPos = pIn->GetCellClicked();

	// 3- Make the needed validations on the read parameters
	if(!(isParametersValid = GameObject::CellObjectValidation(pOut, rotatingGearPos)))
		return;
	// 4- Read whether the direction will be clockwise or not
	pOut->PrintMessage("Choose direction of Gear:  0: Anti-ClockWise and 1: ClockWise");
	clockWise = (bool)(pIn->GetInteger(pOut));
	// 5- Clear status bar
	pOut->ClearStatusBar();
}

void AddRotatingGearAction::Execute() {
	ReadActionParameters();

	// 2-get a pointer to the Grid from the ApplicationManager
	Grid* pGrid = pManager->GetGrid();
	if (isParametersValid) {
		RotatingGear* pRotatingGear = new RotatingGear(rotatingGearPos, clockWise);

		// 3-Add the rotatingGear object to the GameObject of its Cell:
		if (!(pGrid->AddObjectToCell(pRotatingGear))) {
			pGrid->GetOutput()->PrintMessage("There is already a game object in this cell, please try again");
			//delete pRotatingGear;
		}
		//DONE
	}
}

AddRotatingGearAction::~AddRotatingGearAction()
{
}
