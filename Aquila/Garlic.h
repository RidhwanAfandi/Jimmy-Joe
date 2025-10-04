#pragma once

#include "GameObjectManager.h"

class Garlic : public GameObject
{
public:
	float garlicCountdownDuration = 1.0f;
	float garlicCountdownCounter = 0.0f;
	Garlic();
	void Start() override;
	void Update() override;
	void OnCollision(GameObject* collided) override;
	void PostCollision(GameObject* collided) override;
	void Destroy() override;
};