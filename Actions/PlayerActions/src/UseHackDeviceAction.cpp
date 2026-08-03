#include "UseHackDeviceAction.h"
#include "Player.h"
#include "Grid.h"



UseHackDeviceAction::UseHackDeviceAction(ApplicationManager* pApp) : Action(pApp)
{
	hackedPlayerNum = NULL;
	// Initializes the pManager pointer of Action with the passed pointer
}

void UseHackDeviceAction::ReadActionParameters()
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	//pOut->PrintMessage("Click on the player you want to prevent from playing this turn");
	//CellPosition playerPos = pIn->GetCellClicked();
	pCurrentPlayer = pGrid->GetCurrentPlayer();
	pOut->PrintMessage("Enter the number of the player you want to hack:");
	hackedPlayerNum = pIn->GetInteger(pOut);

	pOut->ClearStatusBar();
}

void UseHackDeviceAction::Execute()
{
	// The first line of any Action Execution is to read its parameter first 
	// and hence initializes its data members
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	if (!(pCurrentPlayer->UseHackDevice())) {
		pGrid->PrintErrorMessage("You have 0 Hack Devices");
	}
	else if (!(pGrid->HackPlayer(hackedPlayerNum))) {
		pGrid->PrintErrorMessage("The player already finished his round or been hacked");
		pCurrentPlayer->BuyHackDevice();
	}
}

UseHackDeviceAction::~UseHackDeviceAction()
{
}