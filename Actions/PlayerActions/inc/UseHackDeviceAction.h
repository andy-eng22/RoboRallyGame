#pragma once
#include "Action.h"
#include "Input.h"
#include "Output.h"
class UseHackDeviceAction :public Action
{
	// Always add action parameters as private data members

	// [Action Parameters]
	Player* pCurrentPlayer;
	int hackedPlayerNum; //pointer to the current player choosing the action
public:

	UseHackDeviceAction(ApplicationManager* pApp);
	virtual void ReadActionParameters(); // Reads action parameters 

	virtual void Execute();

	~UseHackDeviceAction();
};
