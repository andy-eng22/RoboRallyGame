#include "Player.h"
#include "Grid.h"
#include "GameObject.h"

Player::Player(Cell* pCell, int playerNum, string playerName) : stepCount(0), health(MaxPlayerHealth), playerNum(playerNum), playerName(playerName), currDirection(RIGHT)
{
	this->pCell = pCell;

	// Make all the needed initialization or validations
	extendedMemory = false;
	ownedToolKits = 0;
	ownedHackDevices = 0;
	doubleLaser = false;
	shield = false;
	roundFinishedOrHacked = false;
}


// ====== Updating Methods ======

void Player::RotateDirection(bool ClockWise)
{
	if(ClockWise)
		currDirection = (Direction)((currDirection < LEFT) ? currDirection + 1 : 0);
	else
		currDirection = (Direction)((currDirection > UP) ? currDirection - 1 : 3);
}
Direction Player::GetDirection() const
{
	return currDirection;
}

void Player::BuyToolKit(void)
{
	ownedToolKits++;
}
bool Player::UseToolKit(void)
{
	if (ownedToolKits > 0) {
		ownedToolKits--;
		return true;
	}
	else
		return false;
}

void Player::BuyHackDevice(void)
{
	ownedHackDevices++;
}
bool Player::UseHackDevice(void)
{
	if (ownedHackDevices > 0) {
		ownedHackDevices--;
		return true;
	}
	else
		return false;
}

bool Player::BuyDoubleLaser(void)
{
	if (!doubleLaser) {
		doubleLaser = true;
		return true;
	}
	else
		return false;
}
bool Player::UseDoubleLaser(void)
{
	return doubleLaser;
}

bool Player::BuyExtendedMemory(void)
{
	if (!extendedMemory) {
		extendedMemory = true;
		return true;
	}
	else
		return false;
}
bool Player::IfExtendedMemory(void)
{
	return extendedMemory;
}

bool Player::BuyShield(void)
{
	if (!shield) {
		shield = true;
		return true;
	}
	else
		return false;
}

void Player::FinishPlayingRound(void)
{
	roundFinishedOrHacked = true;
}

bool Player::GetRoundIfFinished(void) const
{
	return roundFinishedOrHacked;
}

void Player::ResetRound(void)
{
	roundFinishedOrHacked = false;
	moveCommands.ResetSelectedCommands();
}

void Player::GetAllSelectedCommands(Command selecComm[]) const
{
	for (int i = 0; i < (MaxSelectedCommands + extendedMemory); i++) {
		selecComm[i] = moveCommands.GetCommand(i);
	}
}

bool Player::SelectOrDeselectCommand(Command selecComm, int index)
{
	if (!(moveCommands.RemoveCommand(index))) {
		if (moveCommands.GetSelectedCommandsCount() < (MaxSelectedCommands + extendedMemory)) {
			if (moveCommands.GetSelectedCommandsCount() < health) {
				moveCommands.AddCommand(selecComm, index);
				return true;
			}
		}
		return false;
	}
	return true;
}

// ====== Setters and Getters ======

void Player::SetCell(Cell* cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetHealth(int h)
{
	if (h < 0)
		health = 0;
	else if (h > MaxPlayerHealth)
		health = MaxPlayerHealth;
	else
		health = h;
	///TODO: Do any needed validations
}

int Player::GetHealth()
{
	return this->health;
}

bool Player::HealPlayer()
{
	if (health < MaxPlayerHealth) {
		SetHealth(MaxPlayerHealth);
		return true;
	}
	return false;
}
bool Player::DamagePlayer(int damage)
{
	if (shield) {
		SetHealth(health + shield - damage);
		shield = false;
		return false;
	}
	SetHealth(health - damage);
	return true;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];


	///TODO: use the appropriate output function to draw the player with "playerColor"
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, currDirection/*, playerColor*/);
	//DONE
}

void Player::ClearDrawing(Output* pOut) const
{
	///TODO: Modify the cellColor to draw the correct cellColor (hint: if cell contains non-default cellColor)
	//color cellColor = UI.CellColor;


	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)
	//pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, currDirection, UI.CellColor);
	pOut->ClearPlayer(pCell->GetCellPosition(), playerNum, currDirection);
	//DONE
}

int Player::GetPlayerNumber() const
{
	return playerNum;
}
string Player::GetPlayerName() const
{
	return playerName;
}

// ====== Game Functions ======

void Player::Move(Grid* pGrid)
{
	int x, y;
	GameObject* pGameObject= NULL;
	///TODO: Implement this function using the guidelines mentioned below
	CellPosition newPos = NULL;
	for (int i = 0; (i < MaxSelectedCommands && moveCommands.GetCommand(i) != NO_COMMAND); i++) {
		newPos = pCell->GetCellPosition();
		pGrid->GetOutput()->PrintMessage("Click anywhere to execute the next command");
		pGrid->GetInput()->GetPointClicked(x, y);
		switch (moveCommands.GetCommand(i))
		{
		case MOVE_FORWARD_ONE_STEP:
			newPos.AddCellNum(1, currDirection);
			break;
		case MOVE_FORWARD_TWO_STEPS:
			newPos.AddCellNum(2, currDirection);
			break;
		case MOVE_FORWARD_THREE_STEPS:
			newPos.AddCellNum(3, currDirection);
			break;
		case MOVE_BACKWARD_ONE_STEP:
			newPos.AddCellNum(-1, currDirection);
			break;
		case MOVE_BACKWARD_TWO_STEPS:
			newPos.AddCellNum(-2, currDirection);
			break;
		case MOVE_BACKWARD_THREE_STEPS:
			newPos.AddCellNum(-3, currDirection);
			break;
		case ROTATE_CLOCKWISE:
			RotateDirection(CW);
			pGrid->UpdatePlayerCell(this, newPos);
			continue;
		case ROTATE_COUNTERCLOCKWISE:
			RotateDirection(ACW);
			pGrid->UpdatePlayerCell(this, newPos);
			continue;
		}

		pGrid->UpdatePlayerCell(this, newPos);
		//moveCommands.RemoveCommand(moveCommands.GetCommand(i));

		pGameObject = pCell->GetGameObject();
		if (pGameObject)
			if (typeid(*pGameObject) != typeid(Flag) && typeid(*pGameObject) != typeid(Antenna)) {
				pGameObject->Apply(pGrid, this);
			}

		if (roundFinishedOrHacked)
			break;
	}

	if(pGameObject)
		if (typeid(*pGameObject) == typeid(Flag)) {
			pGameObject->Apply(pGrid, this);
		}
	// - If a player has 5 (could have less) saved moveCommands, the robot will execute the first saved command,
	//		then wait for a mouse click (display a message "Click anywhere to execute the next command").
	//		After executing all the 5 saved commands, the game object effect at the final destination cell will
	//		be applied.
	// 
	// - Use the CellPosition class to help you calculate the destination cell using the current cell
	// - Use the Grid class to update pCell
	// - Don't forget to apply game objects at the final destination cell and check for game ending
	pGrid->GetOutput()->ClearStatusBar();
}

void Player::AppendPlayerInfo(string& playersInfo) const
{
	// TODO: Modify the Info as needed
	playersInfo = playerName + " (P" + to_string(playerNum) + "): (";
	playersInfo += "Cell: " + to_string(GetCell()->GetCellPosition().GetCellNum());
	playersInfo += ", Direc: ";
	switch (currDirection)
	{
	case UP:
		playersInfo += "Up";
		break;
	case RIGHT:
		playersInfo += "Right";
		break;
	case DOWN:
		playersInfo += "Down";
		break;
	case LEFT:
		playersInfo += "Left";
		break;
	}
	playersInfo += ")";
}