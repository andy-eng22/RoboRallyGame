#!/usr/bin/env bash
set -e

mkdir -p Actions/{PlayerActions,DesignerActions} Application Commands GUI Grid GameObjects Players Testing Images CreatedGrids

mv Action.cpp Action.h \
   Actions/

mv RebootAndRepairAction.cpp RebootAndRepairAction.h \
   SelectCommandAction.cpp SelectCommandAction.h \
   UseHackDeviceAction.cpp UseHackDeviceAction.h \
   UseToolKitAction.cpp UseToolKitAction.h \
   Actions/PlayerActions/

mv AddAntennaAction.cpp AddAntennaAction.h \
   AddBeltAction.cpp AddBeltAction.h \
   AddDangerZoneAction.cpp AddDangerZoneAction.h \
   AddFlagAction.cpp AddFlagAction.h \
   AddRotatingGearAction.cpp AddRotatingGearAction.h \
   AddWaterPitAction.cpp AddWaterPitAction.h \
   AddWorkshopAction.cpp AddWorkshopAction.h \
   CopyObjectAction.cpp CopyObjectAction.h \
   CutObjectAction.cpp CutObjectAction.h \
   DeleteGameObject.cpp DeleteGameObject.h \
   ExecuteCommandsAction.cpp ExecuteCommandsAction.h \
   LoadGridAction.cpp LoadGridAction.h \
   PasteObjectAction.cpp PasteObjectAction.h \
   SaveGridAction.cpp SaveGridAction.h \
   Actions/DesignerActions/

mv ApplicationManager.cpp ApplicationManager.h DEFS.h Main.cpp Application/

mv CommandsBar.cpp CommandsBar.h SelectedCommands.cpp SelectedCommands.h Commands/

mv CellPosition.cpp CellPosition.h Input.cpp Input.h Output.cpp Output.h UI_Info.h GUI/

mv Cell.cpp Cell.h Grid.cpp Grid.h Grid/

mv Antenna.cpp Antenna.h Belt.cpp Belt.h DangerZone.cpp DangerZone.h Flag.cpp Flag.h \
   GameObject.cpp GameObject.h RotatingGear.cpp RotatingGear.h WaterPit.cpp WaterPit.h \
   Workshop.cpp Workshop.h GameObjects/

mv Player.cpp Player.h Players/

mv TestCode.cpp Testing/

MODULE_DIRS=(Actions Actions/PlayerActions Actions/DesignerActions Application Commands \
             GUI Grid GameObjects Players CMUgraphicsLib CMUgraphicsLib/jpeg Testing)

for d in "${MODULE_DIRS[@]}"; do
    mkdir -p "$d/src" "$d/inc"
    find "$d" -maxdepth 1 -type f \( -name "*.cpp" -o -name "*.c" \) -exec mv {} "$d/src/" \;
    find "$d" -maxdepth 1 -type f -name "*.h" -exec mv {} "$d/inc/" \;
done

echo "Done. CMUgraphicsLib/, Debug/, and the .sln/.vcxproj* files were left where they are."
