/******************************************************************************/
/*!
\file		RangeEnemy.cpp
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
#include "RangeEnemy.h"
#include "GameObjectManager.h"
#include "Bullet.h"
#include "ExpSpawnerManager.h"
#include <math.h>
#include "EnemyBullet.h"
#include "Garlic.h"
#include "EnemySpawn.h"
#include "GameState_Leaderboard.h"
#include "GameStateManager.h"
#include "SoundManager.h"

RangeEnemy::RangeEnemy() :
    GameObject(TYPE_RANGE_ENEMY),
    enemyType(TYPE_RANGE),
    enemyHealth(0.f),
    enemyAttack(0.f),
    enemySpeed(re_Spd),
    atkSpd(2.f),
    kbForce(10.f),
    expDrp(0),
    waitTime(0.f),
    isAttacking(false)
{
    sortingLayer = 3;
}


RangeEnemy::~RangeEnemy() {

}

namespace {
    float CalculateAngle(float x1, float y1, float x2, float y2) {
        AEVec2 direction = { 0.0f, 0.0f };
        AEVec2 enemyPos = { x1, y1 };
        AEVec2 playerPos = { x2, y2 };
        AEVec2Sub(&direction, &playerPos, &enemyPos);
        float angle = static_cast<float>(atan2(direction.y, direction.x));
        return angle;
    }

    float CalculateDist(float x1, float y1, float x2, float y2) {
        return static_cast<float>(sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)));
    }
}


void RangeEnemy::Start() {
}

void RangeEnemy::Update() {
    
    EnemyMove();
    if (isAttacking) {
        Shoot();
    }
    
}

void RangeEnemy::TakeDamage(float damageTaken)
{
    this->enemyHealth -= damageTaken;

    // Applu Knockback when shot.
    EnemyKnockBack();

    if (this->enemyHealth <= 0)
    {
        ExpSpawnerManager::GetInstance().SpawnExp(posCurr, 2.0f);
        Destroy();

        Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();
        currentScore += e_Hp * 5 * player->level;
    }
}

void RangeEnemy::OnCollision(GameObject* collided) {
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
        player->TakeDamage(this->enemyAttack, this->velCurr.x);
    }
    else if (collided->type == TYPE_PLAYER1) {
        isAttacking = true;
        // Minus Player's Health
        Player* player = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        player->TakeDamage(this->enemyAttack, this->velCurr.x);
    }
    else if (collided->type == TYPE_PLAYER2) {
		isAttacking = true;
		// Minus Player's Health
		Player* player = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);
		player->TakeDamage(this->enemyAttack, this->velCurr.x);
	}

}

void RangeEnemy::Destroy()
{
    PlayAudio(E_Death);
    --spawnNum;
    GameObject::Destroy();
    isActive = false;
    RangeEnemy::~RangeEnemy();
}

void RangeEnemy::EnemyMove() {
    // Accessing all game objects through unique pointers
    Player* player = GameObjectManager::GetInstance().GetPlayerGameObject();
    if (gGameStateCurr == GS_GAME2)
    {
        Player* player1 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(0);
        Player* player2 = GameObjectManager::GetInstance().GetPlayerGameObjectByIndex(1);

        if (!player1->isDead && !player2->isDead)
        {
            if (CalculateDist(this->posCurr.x, this->posCurr.y, player1->posCurr.x, player1->posCurr.y) < CalculateDist(this->posCurr.x, this->posCurr.y, player2->posCurr.x, player2->posCurr.y))
            {
                player = player1;
            }
            else
            {
                player = player2;
            }
        }
        else if (player2->isDead)
        {
            player = player1;
        }
        else if (player1->isDead)
        {
            player = player2;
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

    if (CalculateDist(this->posCurr.x, this->posCurr.y, player->posCurr.x, player->posCurr.y) <= 500.f) {
        this->isAttacking = true;
    }
    else { this->isAttacking = false; }

    if (!isAttacking) {
        // Update enemy's position based on the new velocity
        posCurr.x += velCurr.x * static_cast<float>(AEFrameRateControllerGetFrameTime());
        posCurr.y += velCurr.y * static_cast<float>(AEFrameRateControllerGetFrameTime());
    }
}

void RangeEnemy::EnemyKnockBack() {
    float kbTime = 2.f;
    if (kbTime > 0) {
        kbTime -= static_cast<float>(AEFrameRateControllerGetFrameTime());
        posCurr.x += -velCurr.x * kbForce * static_cast<float>(AEFrameRateControllerGetFrameTime());
        posCurr.y += -velCurr.y * kbForce * static_cast<float>(AEFrameRateControllerGetFrameTime());
    }
}

void RangeEnemy::Shoot() {
    this->atkSpd -= static_cast<float>(AEFrameRateControllerGetFrameTime());
    if (this->atkSpd <= 0) {

        PlayAudio(E_Shoot);
        this->atkSpd = 2.f;

        EnemyBullet* bullet;
        bullet = static_cast<EnemyBullet*>(GameObjectManager::GetInstance().CreateGameObject(TYPE_ENEMY_BULLET, true));
        bullet->enemy = this;
        bullet->velCurr.x = this->velCurr.x * bullet->speed * static_cast<float>(AEFrameRateControllerGetFrameTime());
        bullet->velCurr.y = this->velCurr.y * bullet->speed * static_cast<float>(AEFrameRateControllerGetFrameTime());

        bullet->posCurr.x = this->posCurr.x;
        bullet->posCurr.y = this->posCurr.y;
    }
}

// Spawn an enemy object around the player object.
void RangeEnemySpawn(EnemyType type) {
    // If not spawning Range enemy, return.
    if (type != TYPE_RANGE) {
        return;
    }

    RangeEnemy* enemy;
    Player& player = *GameObjectManager::GetInstance().GetPlayerGameObject();
    // Create enemy from the GameObjectManager
    enemy = static_cast<RangeEnemy*>(GameObjectManager::GetInstance().CreateGameObject(TYPE_RANGE_ENEMY, true));

    
    switch (type) {
    case TYPE_RANGE:
        enemy->enemyType = type;
        enemy->enemyHealth = re_Hp;
        enemy->enemyAttack = re_Atk;
        enemy->expDrp = re_Drp;
        // Set enemy scale. 
        enemy->scale = { 100.f,100.f };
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
