## Game Description:

### Game Objects:

Game objects are the objects put in different cells on the grid as obstacles or aids for the players. Their mechanisms only work when a player steps into its cell exactly after executing a command, not just passing over it

* Flag: step into its cell to win the game. Players usually target it to win
* Antenna: this decides which player will start each round, based on which is closer to it. Players may try to get closer or further from it, depending on their strategy
* WaterPit: stepping into it will make the player dies/loses instantly, players have to avoid
* DagerZone: stepping into it takes one health point out of the player; players will usually try to avoid it unless necessary
* RotatingGear: stepping into it will cause the player to rotate once along the gear's direction (clockwise/anti-clockwise). Players could use it as a needed extra rotation
* Belt: Stepping into its start will teleport the player to its end. Players may use it for moving around to other places
* Workshop: it's where players can buy different tools or repair (refill health). Tools could be bought:

  * Double Laser: the player deals 2 damage points when shooting someone
  * Extra Memory: allows the player to execute an extra command per round
  * Toolkit: raise the player's health by one without skipping his turn
  * Hack Device: allow the players to cancel another player's play for a round

### Design Mode:

This mode is used to create grids (basically, the game map). The mode's actions:

* Change Mode (Arrow): to change to play mode with the current grid
* Load Grid: to load a pre-saved grid to play with
* Save Grid: to save a newly created grid to play with later
* Add Object: an action to add each type of game object to the grid
* Copy: to copy a game object
* Cut: to cut a game object from some cell
* Paste: to paste the object in the clipboard (previously copied/cut)

### Play Mode:

This mode is used to play the actual game with multiple players (there is a pre-saved grid "MediumLevel" to try). The mode's actions:

* Change Mode (Arrow): to change to design mode
* Play Game: start a new game with 2-4 players
* Select Command: in each player's round, select or remove a movement command from the available commands in the commands bar to execute later
* Execute Command: in each player's round, execute the selected commands one by one, ending the player's round
* Use Tools: an action to use each type of tool that could be bought from workshops (players start the game with none of them)
* Reboot \& Repair: to refill the player's health, but skipping playing this round
* Shooting Phase (not an action): at the end of each round, each player shoots at all players in the same lane that he/she is looking in their direction

### Commands Bar:

The bottom bar in play mode has two sections:

* Available Commands: that the player uses the "select command" action to select the commands he's gonna execute for his play, or remove a selected command by clicking it again. They start as 10 commands, but they are correlated with the player's health, so the less his health, the fewer commands there are to choose from
* Selected Commands: that's where the commands that the player chose appear in the order they will be executed in when clicking "execute command" action

## Development Description:

### Program Running Notes:

#### Using Makefile Build Files:

* Running the Makefile "all" rule puts all the output/object files in the "build" directory, with the executable being "build/out/app.exe"
* The Makefile-created executable is not very dependable in running time errors due to the lack of debugging and dynamic allocation provided utilities/dependencies that Visual Studio uses don't exist

#### Using Visual Studio Run Option:

* Running the program through Visual Studio by opening the "PT-Project.sln" solution, and all its building output/object files are in the "DEBUG" directory
* More dependable and smooth-running executable as long as run by the run button in the VS GUI

### Code Description:

The code is almost fully modular, and constant variables are based on the later game customizations or improvements

