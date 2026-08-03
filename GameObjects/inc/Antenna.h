#pragma once
#include "GameObject.h"
#include <fstream>

class Antenna :public GameObject
{
	static int antennaCount;
public:
	Antenna(const CellPosition & antennaPosition);
	static int GetAntennaCount();
	virtual void Draw(Output* pOut) const; // Draws an antenna
	virtual void Apply(Grid* pGrid, Player* pPlayer); // Applys the effect of the antenna by deciding the players turns
	virtual void Save(ofstream& OutFile) override;
	virtual void Load(ifstream& Infile) override;

	virtual GameObject* Clone(CellPosition pos, GameObject* pObject) override;

	virtual ~Antenna();
};

