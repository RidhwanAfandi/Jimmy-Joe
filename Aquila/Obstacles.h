#pragma once

#include "GameObjectManager.h"
#include "ParticleSystem.h"

class Obstacles : public GameObject
{

public:
	float timeToDestroy;
	float currentCounter;
	int expToSpawn;
	bool destructionStarted;

	Obstacles();
	void Update() override;
	void Destroy() override;
	void FinishDestruction();
};

