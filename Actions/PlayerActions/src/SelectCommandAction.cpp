#include "SelectCommandAction.h"
#include "SelectedCommands.h"
#include "Grid.h"



SelectCommandAction::SelectCommandAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void SelectCommandAction::ReadActionParameters()
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	pPlayer = pGrid->GetCurrentPlayer();
	pOut->PrintMessage("Click on the command you want to select or the command you selected to remove it");
	commandIndex = pIn->GetSelectedCommandIndex();
	if (selectedCommand = pGrid->GetCommandsBar()->GetCommandFromAvailable(commandIndex))
		isParametersValid = true;
	else {
		pOut->PrintMessage("You are pointing outsid the available commands, please try again");
		return;
	}

	pOut->ClearStatusBar();
}

void SelectCommandAction::Execute()
{
	// The first line of any Action Execution is to read its parameter first 
	// and hence initializes its data members
	ReadActionParameters();
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	if (isParametersValid) {
		if (!(pPlayer->SelectOrDeselectCommand(selectedCommand, commandIndex))) {
			pManager->GetGrid()->PrintErrorMessage("You Reached Your Command Limit, try to remove if you want another one");
			return;
		}
		pManager->GetGrid()->GetCommandsBar()->DrawCommandsBar(pManager->GetGrid()->GetOutput(), *(pManager->GetGrid()->GetCurrentPlayer()));
	}
}

SelectCommandAction::~SelectCommandAction()
{
}