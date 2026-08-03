#pragma once
#include "Action.h"
#include "GameObject.h"

class CutObjectAction : public Action {
    CellPosition targetPos;
    GameObject* pCopiedObject;
public:
    CutObjectAction(ApplicationManager* pApp);
    virtual void ReadActionParameters();
    virtual void Execute();
    virtual ~CutObjectAction();
};
