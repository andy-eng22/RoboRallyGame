#pragma once
#include "Action.h"
#include "GameObject.h"

class PasteObjectAction : public Action {
    CellPosition targetPos; // Position where the object will be pasted
    GameObject* pPastedObject;
public:
    PasteObjectAction(ApplicationManager* pApp);

    virtual void ReadActionParameters();
    virtual void Execute();

    virtual ~PasteObjectAction();
};