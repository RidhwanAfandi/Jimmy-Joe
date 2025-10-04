
#include "GameObjectManager.h"
#include "EnemyBullet.h"

EnemyBullet::EnemyBullet()
	: GameObject(TYPE_ENEMY_BULLET),
	enemy(nullptr)
{
	scale = { 50.f,50.f };
	velCurr = { 0.f,0.f };
}

EnemyBullet::~EnemyBullet() {

}


void EnemyBullet::Start() {

}

void EnemyBullet::Update() {

	MoveBullet();

	objectAge += static_cast<float>(AEFrameRateControllerGetFrameTime());
	if (objectAge >= bulletLifespan) {
		Destroy();
	}
}

void EnemyBullet::OnCollision(GameObject* collided) {

	Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();

	if (collided->type == TYPE_PLAYER) {
		player->TakeDamage(this->enemy->enemyAttack, this->velCurr.x * 0.1f);

		// Destroy Bullet
		Destroy();
	}
}

void EnemyBullet::Destroy() {
	GameObject::Destroy();
	isActive = false;
	EnemyBullet::~EnemyBullet();
}

void EnemyBullet::MoveBullet() {

	posPrev = posCurr;

	posCurr.x += static_cast<f32>(velCurr.x * AEFrameRateControllerGetFrameTime());
	posCurr.y += static_cast<f32>(velCurr.y * AEFrameRateControllerGetFrameTime());

}