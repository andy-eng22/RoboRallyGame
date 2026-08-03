#include "Grid.h"
#include <fstream>
#include "Cell.h"
#include "GameObject.h"
#include "Player.h"
#include "Flag.h"
#include "Belt.h"
#include "DangerZone.h"
#include "Antenna.h"
#include "RotatingGear.h"
#include "WaterPit.h"
#include "Workshop.h"


Grid::Grid(Input* pIn, Output* pOut) : pIn(pIn), pOut(pOut), flagCell(NULL), antennaCell(NULL), playersCount(2) // Initializing pIn, pOut
{
	// Allocate the Cell Objects of the CellList
	for (int i = NumVerticalCells - 1; i >= 0; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			CellList[i][j] = new Cell(i, j);
		}
	}
	livingPlayers = 0;
	for (int i = 0; i < playersCount; i++)
	{
		PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i, "Anonymous"); // first cell
		livingPlayers |= (1 << i);
		playerOrder[i] = i;
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize Clipboard with NULL
	Clipboard = NULL;

	// Initialize endGame with false
	endGame = false;
}

void Grid::ResetGame()
{
	ResetGrid();
	string name;
	for (int i = 0; i < playersCount; i++)
	{
		delete PlayerList[i];
	}
	pOut->PrintMessage("Enter how many players playing this game (2-4):");
	playersCount = pIn->GetInteger(pOut);
	livingPlayers = 0;
	for (int i = 0; i < playersCount; i++)
	{
		pOut->PrintMessage("Enter Player " + to_string(i) + "'s Name:");
		name = pIn->GetString(pOut);
		PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i, name); // first cell
		PlayerList[i]->Draw(pOut); // initially draw players in the first cell
		livingPlayers |= (1 << i);
		playerOrder[i] = i;
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize Clipboard with NULL
	Clipboard = NULL;

	// Initialize endGame with false
	endGame = false;

	antennaCell->GetGameObject()->Apply(this, GetCurrentPlayer());
}

void Grid::ResetGrid() const
{
	pOut->ClearCommandsBar();
	pOut->ClearGridArea();
	// 1- Draw game objects
	for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // left to right
		{
			CellList[i][j]->DrawCellOrGameObject(pOut);
		}
	}
	for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // left to right
		{
			CellList[i][j]->DrawBelt(pOut);
		}
	}
}

void Grid::ReorderPlayersTurns()
{
	int temp = playerOrder[currPlayerNumber];
	for (int i = currPlayerNumber; i > 0; i--) {
		playerOrder[i] = playerOrder[i-1];
	}
	playerOrder[0] = temp;
}

void Grid::StartShootingPhase()
{
	int x, y;
	int hCell1, vCell1, hCell2, vCell2;
	Direction direc1, direc2;
	for (int i = 0; i < playersCount; i++) {
		vCell1 = PlayerList[i]->GetCell()->GetCellPosition().VCell();
		hCell1 = PlayerList[i]->GetCell()->GetCellPosition().HCell();
		direc1 = PlayerList[i]->GetDirection();
		for (int j = (i+1); j < playersCount; j++) {
			vCell2 = PlayerList[j]->GetCell()->GetCellPosition().VCell();
			hCell2 = PlayerList[j]->GetCell()->GetCellPosition().HCell();
			direc2 = PlayerList[j]->GetDirection();
			if ((hCell1 == hCell2) && (vCell1 == vCell2)) {
				if ((j - i == 1) && (i != 1)) {
					if (direc1 == DOWN) {
						pOut->PrintMessage(PlayerList[i]->GetPlayerName() + " is going to shoot " + PlayerList[j]->GetPlayerName());
						pIn->GetPointClicked(x, y);
						PlayerList[j]->DamagePlayer(1 + (PlayerList[i]->UseDoubleLaser()));
						UpdateInterface();
					}
					if (direc2 == UP) {
						pOut->PrintMessage(PlayerList[j]->GetPlayerName() + " is going to shoot " + PlayerList[i]->GetPlayerName());
						pIn->GetPointClicked(x, y);
						PlayerList[i]->DamagePlayer(1 + (PlayerList[j]->UseDoubleLaser()));
						UpdateInterface();
					}
				}
				else if (j - i == 2) {
					if (direc1 == LEFT) {
						pOut->PrintMessage(PlayerList[i]->GetPlayerName() + " is going to shoot " + PlayerList[j]->GetPlayerName());
						pIn->GetPointClicked(x, y);
						PlayerList[j]->DamagePlayer(1 + (PlayerList[i]->UseDoubleLaser()));
						UpdateInterface();
					}
					if (direc2 == RIGHT) {
						pOut->PrintMessage(PlayerList[j]->GetPlayerName() + " is going to shoot " + PlayerList[i]->GetPlayerName());
						pIn->GetPointClicked(x, y);
						PlayerList[i]->DamagePlayer(1 + (PlayerList[j]->UseDoubleLaser()));
						UpdateInterface();
					}
				}
				else {
					if (direc1 == LEFT) {
						pOut->PrintMessage(PlayerList[i]->GetPlayerName() + " is going to shoot " + PlayerList[j]->GetPlayerName());
						pIn->GetPointClicked(x, y);
						PlayerList[j]->DamagePlayer(1 + (PlayerList[i]->UseDoubleLaser()));
						UpdateInterface();
					}
					if (direc2 == RIGHT) {
						pOut->PrintMessage(PlayerList[j]->GetPlayerName() + " is going to shoot " + PlayerList[i]->GetPlayerName());
						pIn->GetPointClicked(x, y);
						PlayerList[i]->DamagePlayer(1 + (PlayerList[j]->UseDoubleLaser()));
						UpdateInterface();
					}
				}
			}
			else if (hCell1 == hCell2) {
				if (direc1 == ((vCell1 > vCell2) ? UP : DOWN)) {
					pOut->PrintMessage(PlayerList[i]->GetPlayerName() + " is going to shoot " + PlayerList[j]->GetPlayerName());
					pIn->GetPointClicked(x, y);
					PlayerList[j]->DamagePlayer(1 + (PlayerList[i]->UseDoubleLaser()));
					UpdateInterface();
				}
				if (direc2 == ((vCell2 > vCell1) ? UP : DOWN)) {
					pOut->PrintMessage(PlayerList[j]->GetPlayerName() + " is going to shoot " + PlayerList[i]->GetPlayerName());
					pIn->GetPointClicked(x, y);
					PlayerList[i]->DamagePlayer(1 + (PlayerList[j]->UseDoubleLaser()));
					UpdateInterface();
				}
			}
			else if (vCell1 == vCell2) {
				if (direc1 == ((hCell1 > hCell2) ? LEFT : RIGHT)) {
					pOut->PrintMessage(PlayerList[i]->GetPlayerName() + " is going to shoot " + PlayerList[j]->GetPlayerName());
					pIn->GetPointClicked(x, y);
					PlayerList[j]->DamagePlayer(1 + (PlayerList[i]->UseDoubleLaser()));
					UpdateInterface();
				}
				if (direc2 == ((hCell2 > hCell1) ? LEFT : RIGHT)) {
					pOut->PrintMessage(PlayerList[j]->GetPlayerName() + " is going to shoot " + PlayerList[i]->GetPlayerName());
					pIn->GetPointClicked(x, y);
					PlayerList[i]->DamagePlayer(1 + (PlayerList[j]->UseDoubleLaser()));
					UpdateInterface();
				}
			}
		}
	}
}

void Grid::EndRound()
{
	ResetGrid();
	UpdateInterface();
	pOut->ClearCommandsBar();
	StartShootingPhase();
	GetAntennaCell()->GetGameObject()->Apply(this, GetCurrentPlayer());
}

bool Grid::IsGridComplete() const
{
	if (!antennaCell) {
		pOut->PrintMessage("A grid must contain an Antenna, please add one first");
		return false;
	}
	else if (!flagCell) {
		pOut->PrintMessage("A grid must contain a Flag, please add one first");
		return false;
	}
	else
		return true;
}

// ========= Adding or Removing GameObjects to Cells =========


bool Grid::AddObjectToCell(GameObject* pNewObject)  // think if any validation is needed
{
	// Get the cell position of pNewObject
	CellPosition pos = pNewObject->GetPosition();
	if (pos.GetCellNum() == 1 || pos.GetCellNum() == 55) {
		return false;
	}

	if (pos.IsValidCell()) // Check if valid position
	{
		// Get the previous GameObject of the Cell
		GameObject* pPrevObject = CellList[pos.VCell()][pos.HCell()]->GetGameObject();
		if (pPrevObject)  // the cell already contains a game object
			return false; // do NOT add and return false
		else {
			// Set the game object of the Cell with the new game object
			CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject);
			if (typeid(*pNewObject) == typeid(Flag))
				flagCell = CellList[pos.VCell()][pos.HCell()];
			else if (typeid(*pNewObject) == typeid(Antenna))
				antennaCell = CellList[pos.VCell()][pos.HCell()];
			return true; // indicating that addition is done
		}
	}
	return false; // if not a valid position
}

GameObject* Grid::Get_object_pos(const CellPosition& pos) const
{
	if (pos.IsValidCell()) // Check if the position is valid
	{
		Cell* pCell = CellList[pos.VCell()][pos.HCell()]; // Get the cell at this position
		return pCell->GetGameObject(); // Retrieve the game object from the cell
	}
	return NULL; // Return NULL if the position is invalid
}

// Note: You may need to change the return type of this function (Think)
void Grid::RemoveObjectFromCell(const CellPosition& pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		Cell * pObjectCell = CellList[pos.VCell()][pos.HCell()];
		GameObject* pDeleteObject = pObjectCell->GetGameObject();
		// Note: you can deallocate the object here before setting the pointer to null if it is needed
		if (pDeleteObject) {
			if (typeid(*pDeleteObject) == typeid(Flag))
				flagCell = NULL;
			else if (typeid(*pDeleteObject) == typeid(Antenna))
				antennaCell = NULL;
			delete  pObjectCell->GetGameObject();
			pObjectCell->SetGameObject(NULL);
		}
	}
}


void Grid::UpdatePlayerCell(Player* player, const CellPosition& newPosition)
{
	// Clear the player's triangle from the old cell position
	player->ClearDrawing(pOut);
	if (player->GetCell()->GetGameObject())
		player->GetCell()->GetGameObject()->Draw(pOut);
	// Set the player's CELL with the new position
	Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);

	// Draw the player's triangle on the new cell position
	UpdateInterface();
}


// ========= Setters and Getters Functions =========


Input* Grid::GetInput() const
{
	return pIn;
}

Output* Grid::GetOutput() const
{
	return pOut;
}

void Grid::SetClipboard(GameObject* gameObject) // to be used in copy/cut
{
	if (Clipboard)
		delete Clipboard;
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	Clipboard = gameObject;
}

GameObject* Grid::GetClipboard() const // to be used in paste
{
	return Clipboard;
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

void Grid::AdvanceCurrentPlayer()
{
	pOut->ClearCommandsBar();
	currPlayerNumber = (currPlayerNumber + 1) % playersCount; // this generates value from 0 to playersCount - 1
	if (GetCurrentPlayer()->GetRoundIfFinished())
		pOut->PrintMessage("You Won't play this round");
	else
		commandsBar.RefreshAvailableCommands(PlayerList[playerOrder[currPlayerNumber]]->GetHealth());
	UpdateInterface();
}


int Grid::GetWinnerPlayerNum() const
{
	return winnerPlayerNum;
}
void Grid::SetWinnerPlayerNum(int winner)
{
	winnerPlayerNum = winner;
}

char Grid::GetLivingPlayers() const
{
	return livingPlayers;
}
void Grid::SetDeadPlayer(int playerNum)
{
	livingPlayers &= ~(1 << playerNum);
}

bool Grid::HackPlayer(int playerNum)
{
	if (!(PlayerList[playerNum]->GetRoundIfFinished())) {
		PlayerList[playerNum]->FinishPlayingRound();
		return true;
	}
	return false;
}

// ========= Other Getters =========


Player* Grid::GetCurrentPlayer() const
{
	return PlayerList[playerOrder[currPlayerNumber]];
}

int Grid::GetCurrentPlayerNum() const
{
	return playerOrder[currPlayerNumber];
}

void Grid::SetCurrentPlayerNum(int currNum)
{
	currPlayerNumber= currNum;
}

CommandsBar* Grid::GetCommandsBar()
{
	return &commandsBar;
}


Cell* Grid::GetFlagCell() const
{
	return flagCell;
}
Cell* Grid::GetAntennaCell() const
{
	return antennaCell;
}


int Grid::GetPlayersCount() const
{
	return playersCount;
}


// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		ResetGrid();
	}
	else // In PLAY Mode
	{
		for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				CellList[i][j]->DrawBelt(pOut);
			}
		}
		// 3- Draw players
		for (int i = 0; i < playersCount; i++)
		{
			PlayerList[i]->Draw(pOut);
		}
		pOut->ClearPlayerInfo();
		// 1- Print Player's Info
		string playerInfo;
		for (int i = 0; i < playersCount; i++)
		{
			PlayerList[i]->AppendPlayerInfo(playerInfo); // passed by reference
			pOut->PrintPlayerInfo(playerInfo, i, PlayerList[i]->GetHealth());
		}
		commandsBar.DrawCommandsBar(pOut, *GetCurrentPlayer());

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cgame objects do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOut->PrintMessage(msg);
	int x, y;
	pIn->GetPointClicked(x, y);
	pOut->ClearStatusBar();
}

void Grid::SaveAll(std::ofstream& OutFile, const std::type_info& Type)
{
	int count = 0;
	// Count objects of the specified type
	for (int i = 0; i < NumVerticalCells; ++i)
	{
		for (int j = 0; j < NumHorizontalCells; ++j)
		{
			GameObject* pGameObject = CellList[i][j]->GetGameObject();
			if (pGameObject && typeid(*pGameObject) == Type)
			{
				count++;
			}
		}
	}

	// Write the count to the file
	OutFile << count << std::endl;

	for (int i = 0; i < NumVerticalCells; ++i)
	{
		for (int j = 0; j < NumHorizontalCells; ++j)
		{
			GameObject* pGameObject = CellList[i][j]->GetGameObject();
			if (pGameObject && typeid(*pGameObject) == Type)
			{
				pGameObject->Save(OutFile);
			}
		}
	}
}


void Grid::LoadAll(std::ifstream& InFile, Objectschoise Type) {
	int count;
	InFile >> count; // Read the number of objects of this type
	int cellNum;
	for (int i = 0; i < count; ++i)
	{
		GameObject* pGameObject = nullptr;

		// Create an object of the correct type
		switch (Type)
		{
		case flag:
			InFile >> cellNum;
			pGameObject = new Flag(CellPosition::GetCellPositionFromNum(cellNum));
			break;
		case water_pit:
			InFile >> cellNum;
			pGameObject = new WaterPit(CellPosition::GetCellPositionFromNum(cellNum));
			break;
		case danger_zone:
			InFile >> cellNum;
			pGameObject = new DangerZone(CellPosition::GetCellPositionFromNum(cellNum));
			break;
		case belt:
			int endCellNum;
			InFile >> cellNum;
			InFile >> endCellNum;
			pGameObject = new Belt(CellPosition::GetCellPositionFromNum(cellNum), CellPosition::GetCellPositionFromNum(endCellNum));
			break;
		case workshop:
			InFile >> cellNum;
			pGameObject = new Workshop(CellPosition::GetCellPositionFromNum(cellNum));
			break;
		case antenna:
			InFile >> cellNum;
			pGameObject = new Antenna(CellPosition::GetCellPositionFromNum(cellNum));
			break;
		case rotating_gear:
			int rotationDirection;
			InFile >> cellNum;
			InFile >> rotationDirection;
			pGameObject = new RotatingGear(CellPosition::GetCellPositionFromNum(cellNum), rotationDirection);
			break;
		}

		if (pGameObject)
		{
			AddObjectToCell(pGameObject);
		}
	}
}

Grid::~Grid()
{
	delete pIn;
	delete pOut;

	// Deallocate the Cell Objects of the CellList
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			delete CellList[i][j];
		}
	}

	// Deallocate the Player Objects of the PlayerList
	for (int i = 0; i < playersCount; i++)
	{
		delete PlayerList[i];
	}
}