#include "CopyObjectAction.h"
#include "Action.h"
#include "Input.h"
#include "Output.h"
#include "ApplicationManager.h"
#include "Grid.h"
#include "Cell.h"

CopyObjectAction::CopyObjectAction(ApplicationManager* pApp) : Action(pApp) {}

void CopyObjectAction::ReadActionParameters() {
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    // Prompt user to select a source cell
    pOut->PrintMessage("Click on the source cell to copy the game object");
    CellPosition cellPos = pIn->GetCellClicked();

    if (!cellPos.IsValidCell()) {
        pOut->PrintMessage("Invalid cell! Action aborted");
        return;
    }

    pCopiedObject = pGrid->Get_object_pos(cellPos);
    if (!pCopiedObject) {
        pOut->PrintMessage("No game object found in the selected cell! Action aborted");
    }
    else
        isParametersValid = true;
}

void CopyObjectAction::Execute() {
    ReadActionParameters();

    pManager->GetGrid()->SetClipboard(pCopiedObject->Clone(pCopiedObject->GetPosition(), pCopiedObject));
    pManager->GetGrid()->GetOutput()->PrintMessage("Game object copied to clipboard");
}

CopyObjectAction::~CopyObjectAction() {}
