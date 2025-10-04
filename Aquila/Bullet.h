#pragma once

#include "GameObjectManager.h"
#include "Player.h"

class Bullet : public GameObject
{
public:
	ParticleSystem sparkParticleSystem;
	Player* player;
	const float bulletLifespan = 3.0f;
	float speed = 0.0f;
	bool showParticles = false;
	Bullet();
	void Deactivate();

	void Init(Player* player, float speed, const AEVec2& pos, float dir, const AEVec2& scale);
	void Start() override;
	void Update() override;
	void OnCollision(GameObject* collided) override;
	void Destroy() override;

	void SetValues(Player* playerToSet, float bulletSpeed);
	void SetPosition(const AEVec2& newPosition);
	void SetDirection(float newDirection);
};