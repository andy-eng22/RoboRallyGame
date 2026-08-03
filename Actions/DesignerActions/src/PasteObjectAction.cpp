#include "PasteObjectAction.h"
#include "Input.h"
#include "Output.h"
#include "ApplicationManager.h"
#include "Grid.h"
#include "Cell.h"
#include "Belt.h"

PasteObjectAction::PasteObjectAction(ApplicationManager* pApp) : Action(pApp) {}

void PasteObjectAction::ReadActionParameters() {
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Paste: Click on the cell to paste the object...");
    targetPos = pIn->GetCellClicked();
    if (!targetPos.IsValidCell()) {
        pOut->PrintMessage("Invalid cell. Action aborted");
        return;
    }

    if (pPastedObject = pGrid->GetClipboard())
        isParametersValid = true;
    else
        pOut->PrintMessage("No game objects stored in the clipboard");

    //pOut->ClearStatusBar();
}

void PasteObjectAction::Execute() {
    
    ReadActionParameters();

    if (isParametersValid) {
        Grid* pGrid = pManager->GetGrid();
        Output* pOut = pGrid->GetOutput();

        if (!pPastedObject) {
            pOut->PrintMessage("Paste: No object in the clipboard. Operation canceled.");
            return;
        }

        pPastedObject = pPastedObject->Clone(targetPos, pPastedObject); // Create a copy of the clipboard object
        if (typeid(*pPastedObject) == typeid(Belt))
            if (!((dynamic_cast<Belt*>(pPastedObject))->GetEndPosition().IsValidCell())) {
                pOut->PrintMessage("Invalid position the belt will end outside the grid, try again else where");
                return;
            }


        if (!(pGrid->AddObjectToCell(pPastedObject)))
            pOut->PrintMessage("There is already a game object in this cell, please try again");
    }
}

PasteObjectAction::~PasteObjectAction() {}