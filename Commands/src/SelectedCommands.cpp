#include "SelectedCommands.h"
#include "Grid.h"



SelectedCommands::SelectedCommands()
{
	ResetSelectedCommands();
}


void SelectedCommands::AddCommand(Command selecComm, int index)
{
	commandsIndecies[selectedCommandsCount] = index;
	selectedCommands[selectedCommandsCount++] = selecComm;
}

bool SelectedCommands::RemoveCommand(int index)
{
	bool found = false;
	for (int i = 0; i < (MaxSelectedCommands); i++) {
		if (commandsIndecies[i] == index)
			found = true;
		if (found) {
			commandsIndecies[i] = commandsIndecies[i + 1];
			selectedCommands[i] = selectedCommands[i + 1];
		}
	}
	if (found || (commandsIndecies[MaxSelectedCommands+1] == index)) {
		commandsIndecies[selectedCommandsCount] = -1;
		selectedCommands[selectedCommandsCount--] = NO_COMMAND;
		found = true;
	}
	return found;
}



Command SelectedCommands::GetCommand(int index) const
{
	return selectedCommands[index];
}

int SelectedCommands::GetSelectedCommandsCount() const
{
	return selectedCommandsCount;
}

void SelectedCommands::ResetSelectedCommands(void)
{
	for (int i = 0; i < (MaxSelectedCommands + 1); i++) {
		selectedCommands[i] = NO_COMMAND;
		commandsIndecies[i] = -1;
	}
	selectedCommandsCount = 0;
}


SelectedCommands::~SelectedCommands()
{
}