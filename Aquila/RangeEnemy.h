/******************************************************************************/
/*!
\file		RangeEnemy.h
\author 	Ernest Ho, h.yonghengernest, 2301223
\par    	email: h.yonghengernest@digipen.edu
\date   	February 25, 2024
\brief		File that holds the behaviour function of the Enemys.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#pragma once

#include "GameObjectManager.h"
#include "Player.h"
#include "Enemy.h"


const float re_Hp{ 10.f };
const float re_Atk{ 15.f };
const float re_Spd{ 100.f };

const int re_Drp{ 10 };

class RangeEnemy : public GameObject {
public:
	EnemyType enemyType;

	// Enemy Stats.
	float enemyHealth;
	float enemyAttack;
	float enemySpeed;

	float atkSpd;

	// Knockback when touch by bullet.
	float kbForce;

	// Enemy stops after attacking for 1 second.
	float waitTime;
	bool isAttacking = false;

	// On Death
	int expDrp;

	// Construct a Normal Enemy.
	RangeEnemy();
	~RangeEnemy();

	void Start() override;
	void Update() override;
	void OnCollision(GameObject* collided) override;
	void Destroy() override;

	void TakeDamage(float damageTaken);
	void Shoot();
	void EnemyMove();
	void EnemyKnockBack();
};

void RangeEnemySpawn(EnemyType);