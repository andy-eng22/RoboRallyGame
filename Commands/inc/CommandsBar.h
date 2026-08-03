#pragma once
#include "DEFS.h"
#include "Output.h"
#include "Input.h"

class CommandsBar
{
	// Always add action parameters as private data members
	int availableCommandsCount;
	Command availableCommands[MaxAvailableCommands];
public:

	CommandsBar();

	void DrawCommandsBar(Output* pOut, Player& currPlayer) const;

	void RefreshAvailableCommands(int health);

	Command GetCommandFromAvailable(int index);


	~CommandsBar();
};
