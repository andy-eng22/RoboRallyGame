#pragma once
#include "DEFS.h"
#include "Output.h"
#include "Input.h"
#include "DEFS.h"

#define MaxSelectedCommands 5

class SelectedCommands
{
	// Always add action parameters as private data members

	int selectedCommandsCount;
	Command selectedCommands[MaxSelectedCommands + 1]; // 1- The position of the flag
	int commandsIndecies[MaxSelectedCommands + 1];
public:

	SelectedCommands();

	void AddCommand(Command selecComm, int index);

	bool RemoveCommand(int index);

	int GetSelectedCommandsCount() const;

	Command GetCommand(int index) const;

	void ResetSelectedCommands(void);


	~SelectedCommands();
};
