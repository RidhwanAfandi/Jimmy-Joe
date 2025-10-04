/******************************************************************************/
/*!
\file		EnemyBullet.h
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
#include "RangeEnemy.h"

class EnemyBullet : public GameObject {
public:
	RangeEnemy* enemy;

	const float bulletLifespan = 5.0f;
	float speed = 100.0f;

	EnemyBullet();
	~EnemyBullet();


	void Start() override;
	void Update() override;
	void OnCollision(GameObject* collided) override;
	void Destroy() override;

	void MoveBullet();
};