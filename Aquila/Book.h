#pragma once

#include "GameObjectManager.h"

class Book: public GameObject
{
private:
	int bookIndex = 0;
public:
	Book();
	void Start() override;
	void Update() override;
	void OnCollision(GameObject* collided) override;
	void PostCollision(GameObject* collided) override;
	void Destroy() override;
};