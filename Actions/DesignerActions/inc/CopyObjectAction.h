#pragma once
#include "Action.h"
#include "GameObject.h"

class CopyObjectAction : public Action {
    GameObject* pCopiedObject;
public:
    CopyObjectAction(ApplicationManager* pApp);
    virtual void ReadActionParameters();
    virtual void Execute();
    virtual ~CopyObjectAction();
};
