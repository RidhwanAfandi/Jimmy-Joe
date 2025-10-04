/******************************************************************************/
/*!
\file		Enemy.h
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

#define MaxX 1800
#define MaxY 1650
#define MinOffset 300

const float e_Hp{ 20.f };
const float e_Atk{ 10.f };
const float e_Spd{ 100.f };

const int e_Drp{ 10 };

enum EnemyType {
	TYPE_NORMAL,
	TYPE_RANGE,
	TYPE_ELITE
};

class Enemy : public GameObject{
public:
	EnemyType enemyType;
	
	// Enemy Stats.
	float enemyHealth;
	float enemyAttack;
	float enemySpeed;


	// Knockback when touch by bullet.
	float kbForce;

	// Enemy stops after attacking for 1 second.
	float waitTime;
	bool isAttacking = false;

	// On Death
	int expDrp;

	// Construct a Normal Enemy.
	Enemy();
	~Enemy();

	void Start() override;
	void Update() override;
	void OnCollision(GameObject* collided) override;
	void Destroy() override;

	void TakeDamage(float damageTaken);
	void EnemyMove();
	void EnemyKnockBack();
};

void SpawnEnemy(EnemyType);