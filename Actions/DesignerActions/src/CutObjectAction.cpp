#include "CutObjectAction.h"
#include "Action.h"
#include "Input.h"
#include "Output.h"
#include "ApplicationManager.h"
#include "Grid.h"
#include "Cell.h"

CutObjectAction::CutObjectAction(ApplicationManager* pApp) : Action(pApp) {}

void CutObjectAction::ReadActionParameters() {
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    // Prompt user to select a source cell
    pOut->PrintMessage("Click on the source cell to cut the game object.");
    targetPos = pIn->GetCellClicked();

    if (!targetPos.IsValidCell()) {
        pOut->PrintMessage("Invalid cell! Action aborted");
        return;
    }

    pCopiedObject = pGrid->Get_object_pos(targetPos);
    if (!pCopiedObject) {
        pOut->PrintMessage("No game object found in the selected cell! Action aborted");
    }
    else
        isParametersValid = true;
}

void CutObjectAction::Execute() {
    ReadActionParameters();

    pManager->GetGrid()->SetClipboard(pCopiedObject->Clone(pCopiedObject->GetPosition(), pCopiedObject));
    pManager->GetGrid()->RemoveObjectFromCell(targetPos);
    pManager->GetGrid()->GetOutput()->PrintMessage("Game object cut to clipboard");
}

CutObjectAction::~CutObjectAction() {}
