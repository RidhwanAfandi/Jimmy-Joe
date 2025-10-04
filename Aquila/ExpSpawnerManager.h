#pragma once

#include <queue>

#include "AEEngine.h"
#include "ExpPickup.h"

class ExpSpawnerManager
{
public:
	std::queue<ExpPickup*> expPickUps;
	static ExpSpawnerManager& GetInstance()
	{
		static ExpSpawnerManager expSpawnerManager;
		return expSpawnerManager;
	}
	void SpawnExp(AEVec2 position, float totalExpValue);
	void Free();
private:
	ExpSpawnerManager();
};
