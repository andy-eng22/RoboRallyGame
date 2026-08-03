#include "SaveGridAction.h"
#include "Flag.h"
#include "WaterPit.h"
#include "Antenna.h"
#include "DangerZone.h"
#include "RotatingGear.h"
#include "Workshop.h"
#include "Belt.h"
SaveGridAction::SaveGridAction(ApplicationManager* pApp) : Action(pApp) {

}

void SaveGridAction::ReadActionParameters()
{
    // Get UI pointers
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();
    // Get the filename
    pOut->PrintMessage("Enter the filename to save the grid: ");
    filename = "CreatedGrids\\" + pIn->GetString(pOut) + ".txt";

    // Clear the status bar
    pOut->ClearStatusBar();
}
void SaveGridAction::Execute()
{
    // Get UI pointers
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();
    // Get the filename
    pOut->PrintMessage("Enter the filename to save the grid: ");
    filename = "CreatedGrids\\" + pIn->GetString(pOut) + ".txt";

    // Clear the status bar
    pOut->ClearStatusBar();

    // Open the file
    std::ofstream OutFile(filename);
    if (!OutFile.is_open())
    {
        pGrid->PrintErrorMessage("Error opening file for saving. Click to continue...");
        return;
    }

    // Save all object types in order
    pGrid->SaveAll(OutFile, typeid(Flag));
    pGrid->SaveAll(OutFile, typeid(WaterPit));
    pGrid->SaveAll(OutFile, typeid(DangerZone));
    pGrid->SaveAll(OutFile, typeid(Belt));
    pGrid->SaveAll(OutFile, typeid(Workshop));
    pGrid->SaveAll(OutFile, typeid(Antenna));
    pGrid->SaveAll(OutFile, typeid(RotatingGear));

    OutFile.close();
    pOut->PrintMessage("Grid saved successfully. Click to continue...");
}

SaveGridAction::~SaveGridAction()
{
}