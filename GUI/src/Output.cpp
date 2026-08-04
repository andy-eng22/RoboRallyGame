#include "Output.h"
#include "Input.h"

#include <iostream>
//////////////////////////////////////////////////////////////////////////////////////////

Output::Output()
{
	// Initialize user interface parameters
	UI.InterfaceMode = MODE_DESIGN;

	// Widths and Heights

	UI.StatusBarHeight = 70;
	UI.CommandsBarHeight = 130;
	UI.CommandItemWidth = 70;
	UI.ToolBarHeight = 120;
	UI.MenuItemWidth = 75;
	UI.MenuItemHeight = 90;

	UI.width = 1210; // make it divisible by NumHorizontalCells
	UI.height = 640;
	UI.wx = 5;
	UI.wy = 5;

	UI.CellWidth = UI.width / NumHorizontalCells;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight - UI.CommandsBarHeight) / NumVerticalCells;

	// Pen Colors of messages of status bar and players' info
	UI.MsgColor = DARKRED;
	UI.PlayerInfoColor = DARKSLATEBLUE;

	// Background Colors of toolbar and statusbar 
	UI.ToolBarColor = WHITE;
	UI.StatusBarColor = LIGHTGRAY;
	UI.CommandBarColor = BLACK;

	// Line Colors of the borders of each cell
	UI.GridLineColor = WHITE;

	// Cell Color if Empty & Cell Number Font & Color
	UI.CellColor = LIGHTSLATEBLUE;
	UI.CellNumFont = 13;
	UI.CellNumColor = UI.GridLineColor;


	// Belt Line Width and Color
	UI.BeltLineWidth = 6;
	UI.BeltColor = DARKSLATEBLUE;
	UI.BeltTriangleWidth = UI.CellWidth / 8;
	UI.BeltTriangleHeight = UI.CellHeight / 3;

	// The X and Y Offsets of the Space BEFORE Drawing the Belt (offset from the start X and Y of the Cell)
	UI.BeltXOffset = (UI.CellWidth - 2 * UI.BeltLineWidth) / 5;
	UI.BeltYOffset = (UI.CellHeight / 4) * 3;

	// Flag and Flag Pole Colors
	UI.FlagPoleWidth = 4;
	UI.FlagPoleHeight = UI.CellHeight / 2;
	UI.FlagWidth = UI.CellWidth / 4;
	UI.FlagHeight = UI.FlagPoleHeight / 2;

	UI.FlagColor = RED;
	UI.FlagPoleColor = LIGHTGRAY;


	// Commands X and Y Coordinates
	UI.SpaceBetweenCommandsSlots = 10;
	UI.AvailableCommandsXOffset = 5 + (UI.CommandItemWidth + UI.SpaceBetweenCommandsSlots) * 6;


	// Colors of the 2 Players
	UI.PlayerColors[0] = color(0, 20, 220);		// BLUE
	UI.PlayerColors[1] = color(0, 140, 40);		// GREEN
	UI.PlayerColors[2] = color(160, 0, 10);		// RED
	UI.PlayerColors[3] = color(220, 180, 20);	// YELLOW

	// Create the output window
	pWind = CreateWind(UI.width + 15, UI.height, UI.wx, UI.wy);

	// Change the title
	pWind->ChangeTitle("RoboRally");

	// Create the toolbar, grid area and status bar
	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
	ClearCommandsBar();

	//Items Color (by Student)
	UI.WaterPitsCellColor = DARKBLUE;
	UI.DangerZoneCellColor = RED;

}

////////////////////////////////////////////////////////////////////////////////////////// 

window* Output::CreateWind(int w, int h, int x, int y) const
{
	// The Window Object is created inside the Ouput class
	window* pW = new window(w, h, x, y);
	return pW;
}

////////////////////////////////////////////////////////////////////////////////////////// 

Input* Output::CreateInput() const
{
	// The Input Object is created inside the Output class
	Input* pIn = new Input(pWind);
	return pIn;
}

//======================================================================================//
//								Some Utility Functions										//
//======================================================================================//

int Output::GetCellStartX(const CellPosition& cellPos) const
{
	///TODO: implement the following function as described in Output.h file

	if (cellPos.IsValidCell())
	{
		return cellPos.HCell() * UI.CellWidth;
	}
	else
	{
		return 0;
	}

}

//////////////////////////////////////////////////////////////////////////////////////////

int Output::GetCellStartY(const CellPosition& cellPos) const
{
	///TODO: implement the following function as described in Output.h file

	if (cellPos.IsValidCell())
	{
		return cellPos.VCell() * UI.CellHeight + UI.ToolBarHeight;
	}
	else
	{
		return 0;
	}
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::ClearToolBar() const
{
	// Clear by drawing a rectangle filled with toolbar background color
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawTriangle(int triangleCenterX, int triangleCenterY, int triangleHeight, int triangleWidth, Direction direction, color triangleColor, drawstyle style, int penWidth) const
{
	int x1, y1, x2, y2, x3, y3;

	///TODO: Calculate the coordiantes of the 3 vertices of the triangle based on the passed parameters

	/*if (direction == UP)
	{
		x1 = triangleCenterX - triangleWidth / 2;
		y1 = triangleCenterY + triangleHeight / 2;
		x2 = triangleCenterX + triangleWidth / 2;
		y2 = triangleCenterY + triangleHeight / 2;
		x3 = triangleCenterX;
		y3 = triangleCenterY - triangleHeight / 2;
	}*/
	switch (direction)
	{
	case UP:
		x1 = triangleCenterX - triangleWidth / 2;
		y1 = triangleCenterY + triangleHeight / 2;
		x2 = triangleCenterX + triangleWidth / 2;
		y2 = triangleCenterY + triangleHeight / 2;
		x3 = triangleCenterX;
		y3 = triangleCenterY - triangleHeight / 2;
		break;

		///TODO: Continue the implementation
	case DOWN:
		x1 = triangleCenterX - triangleWidth / 2;
		y1 = triangleCenterY - triangleHeight / 2;
		x2 = triangleCenterX + triangleWidth / 2;
		y2 = triangleCenterY - triangleHeight / 2;
		x3 = triangleCenterX;
		y3 = triangleCenterY + triangleHeight / 2;
		break;
	case RIGHT:
		x1 = triangleCenterX - triangleHeight / 2;
		y1 = triangleCenterY - triangleWidth / 2;
		x2 = triangleCenterX - triangleHeight / 2;
		y2 = triangleCenterY + triangleWidth / 2;
		x3 = triangleCenterX + triangleHeight / 2;
		y3 = triangleCenterY;
		break;
	case LEFT:
		x1 = triangleCenterX + triangleHeight / 2;
		y1 = triangleCenterY - triangleWidth / 2;
		x2 = triangleCenterX + triangleHeight / 2;
		y2 = triangleCenterY + triangleWidth / 2;
		x3 = triangleCenterX - triangleHeight / 2;
		y3 = triangleCenterY;
		break;
	default:
		x1 = 0;
		y1 = 0;
		x2 = 0;
		y2 = 0;
		x3 = 0;
		y3 = 0;
		break;
	}

	pWind->SetPen(triangleColor);
	pWind->SetBrush(triangleColor);

	pWind->DrawTriangle(x1, y1, x2, y2, x3, y3, style);

}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawImageInCell(const CellPosition& cellPos, string image, int width, int height) const
{
	// TODO: Validate the cell position
	if (!cellPos.IsValidCell())
		return;

	int x = GetCellStartX(cellPos) + UI.CellWidth / 6;
	int y = GetCellStartY(cellPos) + UI.CellHeight / 6;

	// TODO: Complete the implementation of this function

	pWind->DrawImage(image, x, y, width, height);

}

//======================================================================================//
//								Interface Functions										//
//======================================================================================//

void Output::ClearStatusBar() const
{
	// Clear drawing a rectangle filled with statusbar background color
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearCommandsBar() const
{
	// Clear drawing a rectangle filled with command bar background color
	pWind->SetPen(UI.CommandBarColor, 1);
	pWind->SetBrush(UI.CommandBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight - UI.CommandsBarHeight, UI.width, UI.height - UI.StatusBarHeight);
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::ClearGridArea() const
{
	// Draw each cell in the Grid: ( NumVerticalCells * NumberHorizontalCells )
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}

}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;

	ClearToolBar(); // in order not to draw above the icons of the other mode when you switch

	// You can draw the tool bar icons in any way you want.
	// Below is one possible way

	// First prepare List of images for each menu item
	// To control the order of these images in the menu, 
	// reoder them in UI_Info.h ==> enum DESIGN_MODE_ITEMS
	// ** MAKE SURE THAT THE IMAGES ARE .JPG FILES **
	string MenuItemImages[DESIGN_ITM_COUNT];
	MenuItemImages[ITM_EXIT_DESIGN] = "Images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "Images\\Menu_SwitchToGame.jpg";

	///TODO: Change the path of the images as needed
	MenuItemImages[ITM_SET_FLAG_CELL] = "Images\\FlagIcon.jpg";


	///TODO: Prepare images for each menu item and add it to the list
	MenuItemImages[ITM_ADD_ANTENNA] = "Images\\AntennaIcon.jpg";
	MenuItemImages[ITM_ADD_WATER_PIT] = "Images\\WaterPitIcon.jpg";
	MenuItemImages[ITM_ADD_BELT] = "Images\\BeltIcon.jpg";
	MenuItemImages[ITM_ADD_DANGER_ZONE] = "Images\\DangerZoneIcon.jpg";
	MenuItemImages[ITM_ADD_WORKSHOP] = "Images\\WorkshopIcon.jpg";
	MenuItemImages[ITM_ADD_ROTATING_GEAR] = "Images\\RotatingGearIcon.jpg";
	MenuItemImages[ITM_COPY_GAME_OBJECT] = "Images\\CopyIcon.jpg";
	MenuItemImages[ITM_CUT_GAME_OBJECT] = "Images\\CutIcon.jpg";
	MenuItemImages[ITM_PASTE_GAME_OBJECT] = "Images\\PasteIcon.jpg";
	MenuItemImages[ITM_DELETE_GAME_OBJECT] = "Images\\DeleteIcon.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "Images\\SaveIcon.jpg";
	MenuItemImages[ITM_OPEN_GRID] = "Images\\OpenGridIcon.jpg";



	//// Draw menu item one image at a time
	for (int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.MenuItemHeight);


}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;

	ClearToolBar(); // in order not to draw above the icons of the other mode when you switch

	// You can draw the tool bar icons in any way you want.
	// Below is one possible way

	// First prepare List of images for each menu item
	// To control the order of these images in the menu, 
	// reoder them in UI_Info.h ==> enum DESIGN_MODE_ITEMS
	// ** MAKE SURE THAT THE IMAGES ARE .JPG FILES **
	string MenuItemImages[PLAY_ITM_COUNT];
	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "Images\\Menu_SwitchToGrid.jpg";

	///TODO: Change the path of the images as needed
	MenuItemImages[ITM_EXECUTE_COMMANDS] = "Images\\ExecuteCommandsIcon.jpg";
	MenuItemImages[ITM_SELECT_COMMAND] = "Images\\SelectCommandIcon.jpg";

	///TODO: Prepare images for each menu item and add it to the list
	MenuItemImages[ITM_REBOOT_REPAIR] = "Images\\RebootRepairIcon.jpg";
	MenuItemImages[ITM_USE_TOOLKIT] = "Images\\UseToolKitIcon.jpg";
	MenuItemImages[ITM_USE_HACKDEVICE] = "Images\\UseHackDeviceIcon.jpg";
	MenuItemImages[ITM_NEW_GAME] = "Images\\NewGameIcon.jpg";
	MenuItemImages[ITM_EXIT_PLAY] = "Images\\Menu_Exit.jpg";



	//// Draw menu item one image at a time
	for (int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.MenuItemHeight);
}

void Output::CreateCommandsBar(Command savedCommands[], int savedCommandsCount, const Command availableCommands[], int availableCommandsCount) const
{
	UI.InterfaceMode = MODE_PLAY;
	//ClearCommandsBar();
	string CommandItemImages[COMMANDS_COUNT];
	CommandItemImages[NO_COMMAND] = "Images\\CommandSlot-grey.jpg";
	CommandItemImages[MOVE_FORWARD_ONE_STEP] = "Images\\MoveOneStepForwardCard.jpg";
	// TODO: Prepare images for more items with .jpg extensions and add them to the list 
	CommandItemImages[MOVE_BACKWARD_ONE_STEP] = "Images\\MoveOneStepBackwardCard.jpg";
	CommandItemImages[MOVE_FORWARD_TWO_STEPS] = "Images\\MoveTwoStepsForwardCard.jpg";
	CommandItemImages[MOVE_BACKWARD_TWO_STEPS] = "Images\\MoveTwoStepsBackwardCard.jpg";
	CommandItemImages[MOVE_FORWARD_THREE_STEPS] = "Images\\MoveThreeStepsForwardCard.jpg";
	CommandItemImages[MOVE_BACKWARD_THREE_STEPS] = "Images\\MoveThreeStepsBackWardCard.jpg";
	CommandItemImages[ROTATE_CLOCKWISE] = "Images\\Rotate90degClockWiseCard.jpg";
	CommandItemImages[ROTATE_COUNTERCLOCKWISE] = "Images\\Rotate90degAntiClockWiseCard.jpg";

	DrawSavedCommands(savedCommands, savedCommandsCount, CommandItemImages);
	DrawAvailableCommands(availableCommands, availableCommandsCount, CommandItemImages);

}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawSavedCommands(Command savedCommands[], int savedCommandsCount, string CommandItemImages[]) const
{
	if (UI.InterfaceMode == MODE_DESIGN)
		return;

	int spaceBetweenSlots = 10;
	for (int i = 0; i < savedCommandsCount; ++i)
	{
		int x = (i+0.5) * (UI.CommandItemWidth + spaceBetweenSlots);
		int y = UI.height - UI.StatusBarHeight - UI.CommandsBarHeight;
		pWind->DrawImage(CommandItemImages[savedCommands[i]], x, y, UI.CommandItemWidth, UI.CommandsBarHeight);
	}
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawAvailableCommands(const Command availableCommands[], int availableCommandsCount, string CommandItemImages[]) const
{
	if (UI.InterfaceMode == MODE_DESIGN)
		return;

	// Define the size and spacing for the available commands
	int availableCommandWidth = UI.CommandItemWidth / 2;
	int availableCommandHeight = UI.CommandsBarHeight / 2;

	// Define the starting position for the available commands
	int startX = UI.AvailableCommandsXOffset;
	int startY = UI.height - UI.StatusBarHeight - UI.CommandsBarHeight;

	// Draw the "Available Commands" text above the command slots
	pWind->SetPen(WHITE);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");
	string availableCommandsText = "Available Commands";
	int textWidth = 0, textHeight = 0; // to be used in the next line as they are passed by reference
	pWind->GetStringSize(textWidth, textHeight, availableCommandsText);
	pWind->DrawString(startX, startY + 2, availableCommandsText);




	UI.AvailableCommandsYOffset = textHeight + 10;  // vertical space between the start of the command bar and the cards of available commands
	// will be used in detecting selected command from the user click
	for (int i = 0; i < availableCommandsCount; ++i)
	{
		int x = startX + i * (availableCommandWidth);
		int y = startY + UI.AvailableCommandsYOffset; // Adjust the Y position to be below the text


		// Draw the command slot (assuming you have an image for the available commands)
		if (availableCommands[i] != NO_COMMAND)
			pWind->DrawImage(CommandItemImages[availableCommands[i]], x, y, availableCommandWidth, availableCommandHeight);


		// Draw the command number below the card
		pWind->SetPen(UI.CellNumColor);
		pWind->SetFont(UI.CellNumFont, BOLD | ITALICIZED, BY_NAME, "Arial");
		int w = 0, h = 0;
		pWind->GetIntegerSize(w, h, i + 1);
		int numX = x + (availableCommandWidth - w) / 2;
		int numY = y + availableCommandHeight + 5; // Adjust the Y position to be below the card
		pWind->DrawInteger(numX, numY, i + 1);
	}
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::PrintMessage(string msg) const	//Prints a message on status bar
{
	ClearStatusBar();	// First clear the status bar from any previous writing

	// Set pen and font before drawing the string on the window
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(18, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.3), msg);
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::ClearPlayerInfo()
{
	// Clear by drawing a rectangle filled with toolbar background color
	pWind->SetPen(UI.ToolBarColor);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle((PLAY_ITM_COUNT * UI.MenuItemWidth), 0, UI.width, UI.ToolBarHeight);
}

void Output::PrintPlayerInfo(string info, int playerNum, int playerHealth)
{
	///TODO: Clear what was written on the toolbar
	//CreatePlayModeToolBar();
	//DONE
	// One of the correct ways to implement the above TODO is to call CreatePlayModeToolBar(); 
	// to clear what was written in the player info (there are other ways too � You are free to use any)

	int w = 0, h = 0;

	///TODO: Calculate the Width and Height of the string if drawn using the current font 
	//       (Use GetStringSize() window function) and set the "w" and "h" variables with its width and height
	pWind->GetStringSize(w, h, info);
	//DONE

	// Set the start X & Y coordinate of drawing the string
	int x = (UI.MenuItemWidth * PLAY_ITM_COUNT) + 30 + ((playerNum % 2) * 300);
	// ( - w ) because x is the coordinate of the start point of the string (upper left)
	int y = 8 + ((playerNum > 1) * (int)((float)UI.ToolBarHeight / 1.9)); // in the Middle of the toolbar height


	// Set the pen and font before drawing the string on the window
	pWind->SetPen(UI.PlayerColors[playerNum]);
	pWind->SetFont(16, BOLD, BY_NAME, "Verdana");

	///TODO: Draw the string "info" in the specified location (x, y)
	pWind->DrawString(x, y, info);
	DrawHealthBar((float)playerHealth, x + 2, y + h, 10.0);
	if (playerHealth <= 0) {
		pWind->SetPen(BLACK, 8);
		pWind->DrawRectangle(x + (w / 4), y - 5, x + ((3 * w) / 4), y + (2 * h), FRAME);
		pWind->SetFont(40, BOLD, BY_NAME, "Arial");
		pWind->DrawString(x + (w / 3) + 5, y - 2, "LOSER");
	}
	//DONE
}
void Output::DrawHealthBar(float playerHealth, int x, int y, float maxHealth)
{
	int rectWidth = 200;
	int rectHeight = 10;
	y = y + 8;
	int y2, x2;
	y2 = y + rectHeight;
	x2 = x + (rectWidth * (playerHealth / maxHealth));
	color rectColor;
	if (playerHealth >= 9.0)
		rectColor = GREEN;
	else if (playerHealth >= 6.0)
		rectColor = ORANGE;
	else if (playerHealth >= 3.0)
		rectColor = ORANGERED;
	else
		rectColor = DARKRED;
	pWind->SetBrush(rectColor);
	pWind->SetPen(rectColor);

	for (int i = 1; i <= playerHealth; i++) {
		pWind->DrawRectangle(x + (rectWidth * (((float)i - 1.0) / maxHealth)) + 1, y, x + (rectWidth * ((float)i / maxHealth)), y2);
	}
	pWind->SetPen(UI.PlayerInfoColor);
	pWind->DrawRectangle(x, y, x2, y2, FRAME);
	pWind->DrawString(x2 + 5, y - 6, to_string((int)playerHealth));
}
void Output::PrintCurrentPlayer(int playerNum, string playerName)
{
	string currPlayer = "Current Player: ";
	pWind->SetFont(24, BOLD, BY_NAME, "Verdana");
	int w, h;
	pWind->GetStringSize(w, h, currPlayer);
	int x = (UI.width - (w + 160));
	int y = (UI.height - UI.StatusBarHeight - (UI.CommandsBarHeight / 2) - (h / 2));

	// Clear drawing a rectangle filled with command bar background color
	pWind->SetPen(UI.CommandBarColor, 1);
	pWind->SetBrush(UI.CommandBarColor);
	pWind->DrawRectangle(x, UI.height - UI.StatusBarHeight - UI.CommandsBarHeight, UI.width, UI.height - UI.StatusBarHeight);

	pWind->SetPen(SNOW);
	pWind->DrawString(x, y, currPlayer);
	pWind->SetPen(UI.PlayerColors[playerNum]);
	pWind->DrawString(x + w + 10, y, playerName);
}

void Output::PrintWinMessage(string playerName)
{
	string winMessage = "Congrats " + playerName + " You Won The Game";
	// Set the pen and font before drawing the string on the window

	int w = 0, h = 0, x, y;

	pWind->SetPen(DARKRED);
	pWind->SetFont(45, BOLD, BY_NAME, "Verdana");
	pWind->GetStringSize(w, h, winMessage);
	x = (UI.width / 2) - (w / 2) + 1;
	y = ((UI.height - h) / 2) - 50;
	pWind->DrawString(x, y, winMessage);

	pWind->SetPen(YELLOW);
	pWind->SetFont(50, PLAIN, BY_NAME, "Verdana");
	pWind->GetStringSize(w, h, winMessage);
	x = (UI.width / 2) - (w / 2);
	y = ((UI.height - h) / 2) - 50;
	pWind->DrawString(x, y, winMessage);
}

void Output::PrintMainMessage(string message, color messColor)
{
	int w = 0, h = 0, x, y;

	pWind->SetPen(messColor);
	pWind->SetFont(40, BOLD, BY_NAME, "Verdana");
	pWind->GetStringSize(w, h, message);
	x = (UI.width / 2) - (w / 2);
	y = ((UI.height - h) / 2) - 50;
	pWind->DrawString(x, y, message);

	PrintMessage("Click To Continue");
}

//======================================================================================//
//			         			Game Drawing Functions   								//
//======================================================================================//

void Output::DrawCell(const CellPosition& cellPos, color cellColor) const
{
	// Get the Cell Number (from 1 to NumVerticalCells*NumHorizontalCells) and the X & Y of its upper left corner
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	// ----- 1- Draw the cell itself (background) --> Filled Rectangle -----
	pWind->SetPen(UI.GridLineColor, 1);

	pWind->SetBrush(cellColor);


	///TODO: Draw the Cell Rectangle using the appropriate coordinates
	//       using cellStartX, cellStartY, UI.CellWidth, UI.CellHeight
	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	// ----- 2- Draw the CELL number (the small number at the bottom right of the cell) -----
	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Verdana");

	int w = 0, h = 0;

	///TODO: Get the Width and Height of the Cell Number if written using the current font 
	//       (Use GetIntegerSize() window function) and set the "w" and "h" variables with its width and height

	pWind->GetIntegerSize(w, h, cellNum);


	// Calculate X & Y coordinate of the start point of writing the card number (upper left point of the cell num)
	int x = cellStartX + (UI.CellWidth - w - 1);   // space 1 from the end of the cell width
	// ( - w ) because x is for the start point of cell num (num's left corner)
	int y = cellStartY + (UI.CellHeight - h - 1);  // space 1 from the end of the cell height
	// ( - w ) because y is for the start point of cell num (num's upper corner)

///TODO: Draw the cell number in the x and y location

	pWind->DrawInteger(x, y, cellNum);




}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawPlayer(const CellPosition& cellPos, int playerNum, Direction direction, color playerColor) const
{
	// TODO: Validate the cell position and the playerNum, if not valid return
	if (!cellPos.IsValidCell() || playerNum < 0 || playerNum > MaxPlayersCount)
		return;

	// Get the X & Y coordinates of the start point of the cell (its upper left corner)
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	// Calculate the Radius of the Player's Triangle
	int radius = UI.CellWidth / 14; // proportional to cell width

	// Calculate the horizontal space before drawing players triangles (space from the left border of the cell)
	int ySpace = UI.CellHeight / 6; // proportional to cell height

	// Note: Players' Triangles Locations depending on "playerNum" is as follows:
	// Player_0
	// Player_1

	// Calculate the Y coordinate of the center of the player's triangle (based on playerNum)
	int y = cellStartY + ySpace + radius + 2 + ((playerNum % 2) * (4 * radius));
	int x = cellStartX + UI.CellWidth - radius - 30 - ((playerNum > 1) * (5 * radius)); // UI.BeltXOffset is used to draw players' triangles s


	if (playerColor == (color)0)
		playerColor = UI.PlayerColors[playerNum];
	// Calculate the X coordinate of the center of the player's triangle (based on playerNum)
														// AFTER the Belt start vertical line (assuming there is a belt)
														// for not overlapping with belts

	// TODO: Draw the player triangle in center(x,y) and filled with the playerColor passed to the function
	DrawTriangle(x, y, radius * 2, radius * 2, direction, playerColor, FILLED);
	//DONE
}

void Output::ClearPlayer(const CellPosition& cellPos, int playerNum, Direction direction)
{
	// TODO: Validate the cell position and the playerNum, if not valid return
	if (!cellPos.IsValidCell() || playerNum < 0 || playerNum > MaxPlayersCount)
		return;

	// Get the X & Y coordinates of the start point of the cell (its upper left corner)
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	// Calculate the Radius of the Player's Triangle
	int radius = UI.CellWidth / 14; // proportional to cell width

	// Calculate the horizontal space before drawing players triangles (space from the left border of the cell)
	int ySpace = UI.CellHeight / 6; // proportional to cell height

	// Note: Players' Triangles Locations depending on "playerNum" is as follows:
	// Player_0
	// Player_1

	// Calculate the Y coordinate of the center of the player's triangle (based on playerNum)
	int y = cellStartY + ySpace + radius + 2 + ((playerNum % 2) * (4 * radius));
	int x = cellStartX + UI.CellWidth - radius - 30 - ((playerNum > 1) * (5 * radius)); // UI.BeltXOffset is used to draw players' triangles s

	pWind->SetPen(UI.CellColor);
	pWind->SetBrush(UI.CellColor);
	pWind->DrawCircle(x, y, radius * 2);
}

//////////////////////////////////////////////////////////////////////////////////////////

void Output::DrawBelt(const CellPosition& fromCellPos, const CellPosition& toCellPos) const
{
	// TODO: Validate the fromCell and toCell (Must be Horizontal or Vertical, and we can't have the first cell as a starting cell for a belt)
	if (!(fromCellPos.IsValidCell()) || !(toCellPos.IsValidCell()))
		return;
	// Get the start X and Y coordinates of the upper left corner of the fromCell and toCell

	int fromCellStartX = GetCellStartX(fromCellPos);
	int fromCellStartY = GetCellStartY(fromCellPos);
	int toCellStartX = GetCellStartX(toCellPos);
	int toCellStartY = GetCellStartY(toCellPos);
	int beltFromCellX, beltToCellX, beltFromCellY, beltToCellY, beltLength, beltArrowX, beltArrowY;
	Direction beltArrowDirection;

	if (fromCellStartX == toCellStartX) {					// Vertical Belt
		beltFromCellX = fromCellStartX + (UI.CellHeight - UI.BeltYOffset);	//			} Adding offset prallel to belt
		beltToCellX = toCellStartX + (UI.CellHeight - UI.BeltYOffset);		//			}

		beltLength = toCellStartY - fromCellStartY;
		if (beltLength > 0) {								// End cell under start cell
			beltFromCellY = fromCellStartY + (UI.CellHeight - UI.BeltXOffset);		// adding offset collinear to the belt
			beltToCellY = toCellStartY + UI.BeltXOffset;
			beltArrowDirection = DOWN;
		}
		else {												// Start cell under end cell
			beltFromCellY = fromCellStartY + UI.BeltXOffset;
			beltToCellY = toCellStartY + (UI.CellHeight - UI.BeltXOffset);		// adding offset collinear to the belt
			beltArrowDirection = UP;
		}
		beltLength = beltToCellY - beltFromCellY;
		beltArrowX = beltFromCellX;
		beltArrowY = beltFromCellY + beltLength / 2;
	}
	else {
		beltFromCellY = fromCellStartY + UI.BeltYOffset;	//			} Adding offset prallel to belt
		beltToCellY = toCellStartY + UI.BeltYOffset;		//			}

		beltLength = toCellStartX - fromCellStartX;
		if (beltLength > 0) {							// End cell to the right of start cell
			beltFromCellX = fromCellStartX + (UI.CellWidth - UI.BeltXOffset);	// adding offset collinear to the belt
			beltToCellX = toCellStartX + UI.BeltXOffset;
			beltArrowDirection = RIGHT;
		}
		else {											// End cell to the left of start cell
			beltFromCellX = fromCellStartX + UI.BeltXOffset;
			beltToCellX = toCellStartX + (UI.CellWidth - UI.BeltXOffset);		// adding offset collinear to the belt
			beltArrowDirection = LEFT;
		}
		beltLength = beltToCellX - beltFromCellX;
		beltArrowX = beltFromCellX + beltLength / 2;			// setting the arrow triangle in the middle fo the belt
		beltArrowY = beltFromCellY;
	}
	//DONE


	// TODO: Draw the belt line and the triangle at the center of the line pointing to the direction of the belt

	// TODO: 1. Set pen color and width using the appropriate parameters of UI_Info object (UI)
	//       2. Draw the line of the belt using the appropriate coordinates
	pWind->SetPen(UI.BeltColor, UI.BeltLineWidth);
	pWind->DrawLine(beltFromCellX, beltFromCellY, beltToCellX, beltToCellY);
	//DONE

	//int triangleWidth = UI.CellWidth / 4;
	//int triangleHeight = UI.CellHeight / 4;

	// TODO: Draw the triangle at the center of the belt line pointing to the direction of the belt
	DrawTriangle(beltArrowX, beltArrowY, UI.BeltTriangleHeight, UI.BeltTriangleWidth, beltArrowDirection, UI.BeltColor);
	//DONE
}

//////////////////////////////////////////////////////////////////////////////////////////


void Output::DrawFlag(const CellPosition& cellPos) const
{
	// TODO: Validate the cell position
	if (!(cellPos.IsValidCell()))
		return;

	// Get the X and Y coordinates of the start point of the cell (its upper left corner)
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	// TODO: Draw the flag as a line with a triangle connected to it directed to right

	// TODO: 1. Draw the flag pole (the line)
	int flagPoleStartX = cellStartX + ((float)UI.CellWidth / 2.4);
	int flagPoleStartY = cellStartY + UI.CellHeight / 8;

	pWind->SetPen(DARKGRAY);
	pWind->SetBrush(UI.FlagPoleColor);
	pWind->DrawRectangle(flagPoleStartX, flagPoleStartY, flagPoleStartX - ((float)UI.CellWidth / 20), flagPoleStartY + (const int)((float)UI.CellHeight / 1.4), FILLED);
	//DONE

	// 		 2. Draw the flag (the triangle)
	int flagTriDiameter = (int)((float)UI.CellWidth / 4.5);
	int flagTriCenterX = flagPoleStartX + (flagTriDiameter / 2);
	int flagTriCenterY = flagPoleStartY + (flagTriDiameter / 2) + 1;

	DrawTriangle(flagTriCenterX, flagTriCenterY, flagTriDiameter, flagTriDiameter, RIGHT, UI.FlagColor);
	//DONE

}

void Output::DrawRotatingGear(const CellPosition& cellPos, bool clockwise) const
{
	// TODO: Validate the cell position
	if (cellPos.IsValidCell()) {
		// TODO: Draw the rotating gear image in the cell based on the passed direction (clockwise or counter clockwise)
		if (clockwise)
			DrawImageInCell(cellPos, "Images\\RotatingGear_CW.jpg", IMAGE_IN_CELL_WIDTH, IMAGE_IN_CELL_HEIGHT);
		else
			DrawImageInCell(cellPos, "Images\\RotatingGear_ACW.jpg", IMAGE_IN_CELL_WIDTH, IMAGE_IN_CELL_HEIGHT);
	}
	//DONE
}

void Output::DrawAntenna(const CellPosition& cellPos) const
{
	// TODO: Validate the cell position
	if (cellPos.IsValidCell())
		// TODO: Draw the workshop image in the cell
		DrawImageInCell(cellPos, "Images\\Antenna.jpg", IMAGE_IN_CELL_WIDTH, IMAGE_IN_CELL_HEIGHT);
	//DONE
}

void Output::DrawWorkshop(const CellPosition& cellPos) const
{
	// TODO: Validate the cell position
	if (cellPos.IsValidCell())
		// TODO: Draw the workshop image in the cell
		DrawImageInCell(cellPos, "Images\\Workshop.jpg", IMAGE_IN_CELL_WIDTH, IMAGE_IN_CELL_HEIGHT);
	//DONE
}

void Output::DrawDangerZone(const CellPosition& cellPos) const
{
	///TODO: Complete the implementation of the following function
	if (cellPos.IsValidCell())
		DrawCell(cellPos, UI.DangerZoneCellColor);
	//DONE
}

void Output::DrawWaterPit(const CellPosition& cellPos) const
{
	///TODO: Complete the implementation of the following function
	if (cellPos.IsValidCell())
		DrawCell(cellPos, UI.WaterPitsCellColor);
	//DONE
}



Output::~Output()
{
	// deallocating the window object
	delete pWind;
}

