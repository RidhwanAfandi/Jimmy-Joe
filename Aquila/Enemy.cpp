/******************************************************************************/
/*!
\file		Enemy.cpp
\author 	Ernest Ho, h.yonghengernest, 2301223
\par    	email: h.yonghengernest@digipen.edu
\date   	February 25, 2024
\brief		File that holds the behaviour function of the Enemys.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/

#include <AEEngine.h>
#include "Enemy.h"
#include "GameObjectManager.h"
#include "Bullet.h"
#include "ExpSpawnerManager.h"
#include "Garlic.h"
#include "EnemySpawn.h"
#include "GameState_Leaderboard.h"
#include "GameStateManager.h"
#include "SoundManager.h"

float AOEDamageCounter = 0.0f;
float AOEDamageCooldown = 1.0f;

Enemy::Enemy() :
    GameObject(TYPE_ENEMY),
    enemyType(TYPE_NORMAL),
    enemyHealth(0.f),
    enemyAttack(0.f),
    enemySpeed(e_Spd),
    kbForce(10.f),
    expDrp(0),
    waitTime(0.f),
    isAttacking(false)
{
    sortingLayer = 3;    
}


Enemy::~Enemy() {

}

namespace {
    float CalculateAngle(float x1, float y1, float x2, float y2) {
        AEVec2 direction = {0.0f, 0.0f};
        AEVec2 enemyPos = { x1, y1 };
        AEVec2 playerPos = { x2, y2 };
        AEVec2Sub(&direction, &playerPos, &enemyPos);
        float angle = static_cast<float>(atan2(direction.y, direction.x));
        return angle;
    }
}


void Enemy::Start() {
}

void Enemy::Update() {
    if (!isAttacking) {
        EnemyMove();
        waitTime = 0.5f;
    }
    if (isAttacking) {
        waitTime -= static_cast<float>(AEFrameRateControllerGetFrameTime());
        if (waitTime <= 0.f) {
            isAttacking = false;
        }
    }
}

void Enemy::TakeDamage(float damageTaken)
{
    this->enemyHealth -= damageTaken;

    // Applu Knockback when shot.
    EnemyKnockBack();

    if (this->enemyHealth <= 0)
    {
        ExpSpawnerManager::GetInstance().SpawnExp(posCurr, 2.0f);
        Destroy();
        Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();
        currentScore += static_cast<float>(e_Hp * 5 * player->level);
        PlayAudio(E_Death);
    }
}

void Enemy::OnCollision(GameObject* collided) {
    Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();

    if (gGameStateCurr == GS_GAME2)
    {
        Player* player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        Player* player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);

        // check which player is nearer
        float dist1 = sqrt((posCurr.x - player1->posCurr.x) * (posCurr.x - player1->posCurr.x) + (posCurr.y - player1->posCurr.y) * (posCurr.y - player1->posCurr.y));
        float dist2 = sqrt((posCurr.x - player2->posCurr.x) * (posCurr.x - player2->posCurr.x) + (posCurr.y - player2->posCurr.y) * (posCurr.y - player2->posCurr.y));

        if (dist1 < dist2)
        {
            player = player1;
        }
        else
        {
            player = player2;
        }
    }
    AEVec2 dist;
    AEVec2Sub(&dist, &posCurr, &collided->posCurr);

    // Calculate the scalar distance from the vector distance
    float distance = sqrt((dist.x * dist.x) + (dist.y * dist.y));

    if (collided->type == TYPE_BULLET && distance < 100.0f)
    {
        Bullet* bulletGameObject = static_cast<Bullet*>(collided);
        TakeDamage(player->attackPower);
        bulletGameObject->Deactivate();
    }

    if (collided->type == TYPE_PLAYER) {
        isAttacking = true;
        // Minus Player's Health
        player->TakeDamage(this->enemyAttack, this->velCurr.x * .1f);
        // Knock Player Back.
        //player->posCurr.x += this->velCurr.x * .1f;
        //player->posCurr.y += this->velCurr.y * .1f;
    }
    else if (collided->type == TYPE_PLAYER1)
    {
        player = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        isAttacking = true;
        // Minus Player's Health
        player->TakeDamage(this->enemyAttack, this->velCurr.x * .1f);
        // Knock Player Back.
        //player->posCurr.x += this->velCurr.x * .1f;
        //player->posCurr.y += this->velCurr.y * .1f;
    }
    else if (collided->type == TYPE_PLAYER2)
    {
		player = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);
		isAttacking = true;
		// Minus Player's Health
		player->TakeDamage(this->enemyAttack, this->velCurr.x * .1f);
		// Knock Player Back.
		//player->posCurr.x += this->velCurr.x * .1f;
		//player->posCurr.y += this->velCurr.y * .1f;
	}
}

void Enemy::Destroy()
{
    --spawnNum;
    GameObject::Destroy();
    isActive = false;
    Enemy::~Enemy();
}

void Enemy::EnemyMove()  {

    // Accessing all game objects through unique pointers
    Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();

    if (gGameStateCurr == GS_GAME2)
    {
        Player* player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        Player* player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);

        // check if player is alive
        if (!player1->isDead && !player2->isDead)
        {
            // check which player is nearer
			float dist1 = sqrt((posCurr.x - player1->posCurr.x) * (posCurr.x - player1->posCurr.x) + (posCurr.y - player1->posCurr.y) * (posCurr.y - player1->posCurr.y));
			float dist2 = sqrt((posCurr.x - player2->posCurr.x) * (posCurr.x - player2->posCurr.x) + (posCurr.y - player2->posCurr.y) * (posCurr.y - player2->posCurr.y));

			if (dist1 < dist2)
			{
				player = player1;
			}
			else
			{
				player = player2;
			}
		}
        else if (player1->isDead && !player2->isDead)
        {
			player = player2;
		}
        else if (!player1->isDead && player2->isDead)
        {
			player = player1;
		}

    }
    // Set current Position as prev Position before updating position
    posPrev = posCurr;

    // Calculate new direction based on player's current position
    float angle = ::CalculateAngle(posCurr.x,
        posCurr.y,
        player->posCurr.x,
        player->posCurr.y);

    // Update enemy's direction
    dirCurr = angle;

    // Update enemy's velocity based on the new direction
    velCurr.x = static_cast<f32>(cos(dirCurr) * enemySpeed);
    velCurr.y = static_cast<f32>(sin(dirCurr) * enemySpeed);

    // Update enemy's position based on the new velocity
    posCurr.x += velCurr.x * static_cast<float>(AEFrameRateControllerGetFrameTime());
    posCurr.y += velCurr.y * static_cast<float>(AEFrameRateControllerGetFrameTime());
}

void Enemy::EnemyKnockBack() {

    float kbTime = 2.f;
    if (kbTime > 0) {
        kbTime -= static_cast<float>(AEFrameRateControllerGetFrameTime());
        posCurr.x += -velCurr.x * kbForce * static_cast<float>(AEFrameRateControllerGetFrameTime());
        posCurr.y += -velCurr.y * kbForce * static_cast<float>(AEFrameRateControllerGetFrameTime());
    }
}

// Spawn an enemy object around the player object.
void SpawnEnemy(EnemyType type) {
    Enemy* enemy;
    Player& player = *GameObjectManager::GetInstance().GetPlayerGameObject();

    // Create enemy from the GameObjectManager
    enemy = static_cast<Enemy*>(GameObjectManager::GetInstance().CreateGameObject(TYPE_ENEMY, true));


    switch (type) {
    case TYPE_NORMAL:
        enemy->enemyType = type;
        enemy->enemyHealth = e_Hp;
        enemy->enemyAttack = e_Atk;
        enemy->expDrp = e_Drp;
        // Set enemy scale. 
        enemy->scale = { 100.f,100.f };
        break;
    case TYPE_ELITE:
        enemy->enemyType = type;
        enemy->enemyHealth = e_Hp * 5;
        enemy->enemyAttack = e_Atk * 5;
        enemy->expDrp = e_Drp * 2;
        // Set enemy scale. 
        enemy->scale = { 150.f,150.f };
        break;
    };

    enemy->enemyHealth *= player.level;
    enemy->enemyAttack += static_cast<float>(5 * player.level);
    enemy->expDrp += player.level;


    // Get player object current position.
    enemy->posCurr = player.posCurr;

    // Get random offset number.
    int upper{ 700 }, lower{ -700 };
    float offsetX{}, offsetY{};
    // Random X value.
    do {
        offsetX = static_cast<float>((rand() % (upper - lower + 1)) + lower);
    } while (offsetX >= -MinOffset && offsetX <= MinOffset); // Leave a 300 pixel range around player

    // Random Y value.
    do {
        offsetY = static_cast<float>((rand() % (upper - lower + 1)) + lower);
    } while (offsetY >= -MinOffset && offsetY <= MinOffset); // Leave a 300 pixel range around player

    // Add offset value.
    enemy->posCurr.x += offsetX;
    // Limit Game zone X Axis
    if (enemy->posCurr.x > static_cast<f32>(MaxX)) {
        enemy->posCurr.x = static_cast<f32>(MaxX - 1);
    }
    else if (enemy->posCurr.x < static_cast<f32>(-MaxX)) {
        enemy->posCurr.x = static_cast<f32>(-MaxX + 1);
    }
    enemy->posCurr.y += offsetY;
    // Limit Game zone Y Axis
    if (enemy->posCurr.y > static_cast<f32>(MaxY)) {
        enemy->posCurr.y = static_cast<f32>(MaxY - 1);
    }
    else if (enemy->posCurr.y < static_cast<f32>(-MaxY)) {
        enemy->posCurr.y = static_cast<f32>(-MaxY + 1);
    }

    // Set direction 
    enemy->dirCurr = ::CalculateAngle(enemy->posCurr.x, enemy->posCurr.y,
        player.posCurr.x, player.posCurr.y);

    // Set active to true.
    enemy->isActive = true;

    // Set enemy velocity.
    enemy->velCurr.x = static_cast<f32>(cos(enemy->dirCurr) * enemy->enemySpeed);
    enemy->velCurr.y = static_cast<f32>(sin(enemy->dirCurr) * enemy->enemySpeed);

}
