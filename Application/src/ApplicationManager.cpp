#include "ApplicationManager.h"

#include "Grid.h"

///TODO: Add #include for all action types
#include "AddBeltAction.h"
#include "AddRotatingGearAction.h"
#include "AddFlagAction.h"
#include "AddAntennaAction.h"
#include "AddWaterPitAction.h"
#include "AddWorkshopAction.h"
#include "AddDangerZoneAction.h"
#include "SaveGridAction.h"
#include "LoadGridAction.h"
#include "DeleteGameObject.h"

#include "CopyObjectAction.h"
#include "CutObjectAction.h"
#include "PasteObjectAction.h"

#include "RebootAndRepairAction.h"
#include "UseToolKitAction.h"
#include "UseHackDeviceAction.h"

#include "SelectCommandAction.h"
#include "ExecuteCommandsAction.h"

ApplicationManager::ApplicationManager() : playersRound(0)
{
	// Create Input, output and Grid
	pOut = new Output();
	pIn = pOut->CreateInput();
	pGrid = new Grid(pIn, pOut);
}

////////////////////////////////////////////////////////////////////////////////////

ApplicationManager::~ApplicationManager()
{
	delete pGrid;
}

//==================================================================================//
//								Interface Management Functions						//
//==================================================================================//

Grid* ApplicationManager::GetGrid() const
{
	return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
	pGrid->UpdateInterface();
}

//==================================================================================//
//								Actions Related Functions							//
//==================================================================================//

ActionType ApplicationManager::GetUserAction() const
{
	// Ask the input to get the action from the user.
	return pIn->GetUserAction();
}

////////////////////////////////////////////////////////////////////////////////////

// Creates an action and executes it
void ApplicationManager::ExecuteAction(ActionType ActType)
{
	int x, y;
	if (!(pGrid->GetLivingPlayers() & (1 << pGrid->GetCurrentPlayerNum()))) {
		playersRound++;
		pGrid->AdvanceCurrentPlayer();
		return;
	}
	else if (pGrid->GetEndGame() == true) {
		pOut->PrintWinMessage(pGrid->GetCurrentPlayer()->GetPlayerName());
		pIn->GetPointClicked(x, y);
		pGrid->ResetGame();
		return;
	}
	else if (pGrid->GetCurrentPlayer()->GetRoundIfFinished())
	{
		pGrid->GetCurrentPlayer()->ResetRound();
		pGrid->AdvanceCurrentPlayer();
		playersRound++;
		if ((playersRound % pGrid->GetPlayersCount()) == 0) {
			pOut->PrintMainMessage("Round " + to_string(playersRound / pGrid->GetPlayersCount()) + " Passed, Shooting Phase Starting !", color(20, 100, 220));
			pIn->GetPointClicked(x, y);
			pGrid->EndRound();
		}
		return;
	}

	Action* pAct = NULL;

	// According to Action Type, create the corresponding action object
	switch (ActType)
	{

	case EXIT:
		break;

	case TO_PLAY_MODE:					//TODO:
		if (!pGrid->IsGridComplete())
			return;
		pOut->CreatePlayModeToolBar(); // temporary till you made its action class (CHANGE THIS LATTER)
		pOut->PrintMessage("Play");
		pIn->GetPointClicked(x, y);
		pGrid->ResetGame();
		playersRound = 0;
		break;


	case TO_DESIGN_MODE:				//TODO:
		pOut->CreateDesignModeToolBar(); // temporary till you made its action class (CHANGE THIS LATTER)
		pOut->ClearCommandsBar();
		UI.InterfaceMode = MODE_DESIGN;
		pOut->PrintMessage("DESIGN");
		pIn->GetPointClicked(x, y);
		break;


		///TODO: Add a case for EACH Action type in the Design mode or Play mode

	case ADD_BELT:
		pAct = new AddBeltAction(this);
		break;

	case ADD_ROTATING_GEAR:
		// create an object of AddRotatingGearAction here
		pAct = new AddRotatingGearAction(this);
		break;
	case ADD_FLAG:
		// create an object of AddFlagAction here
		pAct = new AddFlagAction(this);
		break;

	case ADD_ANTENNA:
		// create an object of AddFlagAction here
		pAct = new AddAntennaAction(this);
		break;

	case ADD_WATER_PIT:
		// create an object of AddFlagAction here
		pAct = new AddWaterPitAction(this);
		break;

	case ADD_DANGER_ZONE:
		// create an object of AddFlagAction here
		pAct = new AddDangerZoneAction(this);
		break;

	case ADD_WORKSHOP:
		// create an object of AddFlagAction here
		pAct = new AddWorkshopAction(this);
		break;

	case COPY_GAME_OBJECT:
		pAct = new CopyObjectAction(this);
		break;

	case PASTE_GAME_OBJECT:
		pAct = new PasteObjectAction(this);
		break;

	case CUT_GAME_OBJECT:
		pAct = new CutObjectAction(this);
		break;

	case SAVE_GRID:
		if (!pGrid->IsGridComplete())
			return;
		// create an object of AddFlagAction here
		pAct = new SaveGridAction(this);
		break;

	case OPEN_GRID:
		pAct = new LoadGridAction(this);
		break;

	case DELETE_GAME_OBJECT:
		// create an object of AddFlagAction here
		pAct = new DeleteGameObject(this);
		break;

	case SELECT_COMMAND:
		pAct = new SelectCommandAction(this);
		break;

	case EXECUTE_COMMANDS:
		pAct = new ExecuteCommandsAction(this);
		break;

	case REBOOT_REPAIR:
		pAct = new RebootAndRepairAction(this);
		break;

	case USE_CONSUMABLE_TOOLKIT:
		pAct = new UseToolKitAction(this);
		break;

	case USE_CONSUMABLE_HACKDEVICE:
		pAct = new UseHackDeviceAction(this);
		break;

	case NEW_GAME:
		playersRound = 0;
		pGrid->ResetGame();
		break;


	case STATUS:	// a click on the status bar ==> no action
		return;
	}

	// Execute the created action
	if (pAct != NULL)
	{
		pAct->Execute(); // Execute
		delete pAct;	 // Action is not needed any more after executing ==> delete it
		pAct = NULL;
	}


	if (pGrid->GetCurrentPlayer()->GetHealth() <= 0) {
		pGrid->SetDeadPlayer(pGrid->GetCurrentPlayerNum());
		pGrid->GetCurrentPlayer()->ResetRound();
		pGrid->AdvanceCurrentPlayer();
	}

	if (pGrid->GetLivingPlayers() > 0 && !(pGrid->GetLivingPlayers() & (pGrid->GetLivingPlayers() - 1)))
		pGrid->SetEndGame(true);

}
