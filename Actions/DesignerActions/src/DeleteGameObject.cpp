#include "DeleteGameObject.h"

DeleteGameObject::DeleteGameObject(ApplicationManager* pApp) : Action(pApp)
{
    DeleteActive = false;
}

void DeleteGameObject::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    // Indicate to the user that delete mode is active
    pOut->PrintMessage("Delete mode activated. Click on the game object you want to delete");
    // Wait for the user to click a cell
    targetPosition = pIn->GetCellClicked();

    DeleteActive = true;

    // Clear status bar after selection
    pOut->ClearStatusBar();
}

void DeleteGameObject::Execute()
{

    if (!DeleteActive)
    {
        // Ensure action only happens after delete mode is triggered
        ReadActionParameters();
    }

    // Access Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();

    // Validate position
    if (!(targetPosition.IsValidCell()))
    {
        pGrid->PrintErrorMessage("You're pointing outside the cells grid");
        return;
    }

    GameObject* pObject = pGrid->Get_object_pos(targetPosition);

    // Check if an object was deleted
    if (pObject) {
        pGrid->RemoveObjectFromCell(targetPosition);
        pGrid->UpdateInterface();
        pGrid->PrintErrorMessage("Game object deleted successfully!");
    }
    else {
        pGrid->PrintErrorMessage("No game object found in the selected cell");
    }
}

DeleteGameObject::~DeleteGameObject()
{
}
