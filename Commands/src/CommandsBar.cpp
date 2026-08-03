#include <ctime>
#include "Player.h"
#include "CommandsBar.h"



CommandsBar::CommandsBar()
{
	RefreshAvailableCommands(10);
}


void CommandsBar::DrawCommandsBar(Output* pOut, Player& currPlayer) const
{
	Command selectedCommands[MaxSelectedCommands + 1];
	currPlayer.GetAllSelectedCommands(selectedCommands);
	pOut->CreateCommandsBar(selectedCommands, (MaxSelectedCommands + currPlayer.IfExtendedMemory()), availableCommands, availableCommandsCount);
	pOut->PrintCurrentPlayer(currPlayer.GetPlayerNumber(), currPlayer.GetPlayerName());
}


void CommandsBar::RefreshAvailableCommands(int health)
{
	availableCommandsCount = health;
	std::srand(static_cast<unsigned>(std::time(nullptr)));
	for (int i = 0; i < availableCommandsCount/*MaxAvailableCommands*/; i++) {
		//if (i <= availableCommandsCount) {
		availableCommands[i] = (Command)(1 + (rand() % (COMMANDS_COUNT - 1)));
		//}
		//else
		//	availableCommands[i] = NO_COMMAND;
	}
}

Command CommandsBar::GetCommandFromAvailable(int index)
{
	if (index >= 0 && index < availableCommandsCount)
		return availableCommands[index];
	else
		return NO_COMMAND;
}


CommandsBar::~CommandsBar()
{
}