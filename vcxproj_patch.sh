#!/usr/bin/env bash
set -e

PROJ="PT-Project.vcxproj"
FILT="PT-Project.vcxproj.filters"

replace() {
    local old="$1" new="$2"
    local old_esc="${old//\\/\\\\}"
    sed -i "s@Include=\"${old_esc}\"@Include=\"${new}\"@g" "$PROJ" "$FILT"
}

replace "Action.cpp" "Actions/src/Action.cpp"
replace "Action.h"   "Actions/inc/Action.h"

for f in RebootAndRepairAction SelectCommandAction UseHackDeviceAction UseToolKitAction; do
    replace "$f.cpp" "Actions/PlayerActions/src/$f.cpp"
    replace "$f.h"   "Actions/PlayerActions/inc/$f.h"
done

for f in AddAntennaAction AddBeltAction AddDangerZoneAction AddFlagAction \
         AddRotatingGearAction AddWaterPitAction AddWorkshopAction CopyObjectAction \
         CutObjectAction DeleteGameObject ExecuteCommandsAction LoadGridAction \
         PasteObjectAction SaveGridAction; do
    replace "$f.cpp" "Actions/DesignerActions/src/$f.cpp"
    replace "$f.h"   "Actions/DesignerActions/inc/$f.h"
done

replace "ApplicationManager.cpp" "Application/src/ApplicationManager.cpp"
replace "ApplicationManager.h"   "Application/inc/ApplicationManager.h"
replace "DEFS.h"                 "Application/inc/DEFS.h"
replace "Main.cpp"               "Application/src/Main.cpp"

for f in CommandsBar SelectedCommands; do
    replace "$f.cpp" "Commands/src/$f.cpp"
    replace "$f.h"   "Commands/inc/$f.h"
done

for f in CellPosition Input Output; do
    replace "$f.cpp" "GUI/src/$f.cpp"
    replace "$f.h"   "GUI/inc/$f.h"
done
replace "UI_Info.h" "GUI/inc/UI_Info.h"

for f in Cell Grid; do
    replace "$f.cpp" "Grid/src/$f.cpp"
    replace "$f.h"   "Grid/inc/$f.h"
done

for f in Antenna Belt DangerZone Flag GameObject RotatingGear WaterPit Workshop; do
    replace "$f.cpp" "GameObjects/src/$f.cpp"
    replace "$f.h"   "GameObjects/inc/$f.h"
done

replace "Player.cpp" "Players/src/Player.cpp"
replace "Player.h"   "Players/inc/Player.h"

replace "TestCode.cpp" "Testing/src/TestCode.cpp"

for f in CMUgraphics auxil colors image keyqueue mousequeue windowinput; do
    replace "CMUgraphicsLib\\$f.cpp" "CMUgraphicsLib/src/$f.cpp"
    replace "CMUgraphicsLib\\$f.h"   "CMUgraphicsLib/inc/$f.h"
done
replace "CMUgraphicsLib\\error.h"    "CMUgraphicsLib/inc/error.h"
replace "CMUgraphicsLib\\version.h"  "CMUgraphicsLib/inc/version.h"
replace "CMUgraphicsLib\\jpegload.c" "CMUgraphicsLib/src/jpegload.c"
replace "CMUgraphicsLib\\jpegload.h" "CMUgraphicsLib/inc/jpegload.h"

for f in jcomapi jcparam jdapimin jdapistd jdatasrc jdcoefct jdcolor jddctmgr \
         jdinput jdmainct jdmarker jdmaster jdmerge jdphuff jdpostct jdsample \
         jdtrans jidctflt jidctfst jidctint jidctred jmemmgr jmemnobs \
         jquant1 jquant2 jutils; do
    replace "CMUgraphicsLib\\jpeg\\$f.c" "CMUgraphicsLib/jpeg/src/$f.c"
done

for f in jdhuff jerror; do
    replace "CMUgraphicsLib\\jpeg\\$f.c" "CMUgraphicsLib/jpeg/src/$f.c"
    replace "CMUgraphicsLib\\jpeg\\$f.h" "CMUgraphicsLib/jpeg/inc/$f.h"
done

for f in jconfig jdct jinclude jmemsys jmorecfg jpegint jpeglib jversion; do
    replace "CMUgraphicsLib\\jpeg\\$f.h" "CMUgraphicsLib/jpeg/inc/$f.h"
done

for f in jconfig jdct jinclude jmemsys jmorecfg jpegint jpeglib jversion; do
    replace "jpeg/$f.h" "CMUgraphicsLib/jpeg/inc/$f.h"
done

echo "vcxproj + filters paths updated."
