#pragma once

#include <AEEngine.h>
#include <vector>
#include "Collision.h"
#include "GameObjectManager.h"
#include "ParticleSystem.h"
#include "PlayerLevelExpList.h"
#include "Powerup.h"


enum PlayerType
{
    PLAYER,
    PLAYER_1,
    PLAYER_2
};

class Player : public GameObject
{
public:
    // bullets
    const size_t maxBullets = 30; // Maximum number of bullets available at any time

    float hp;
    float stamina;
    float attackPower;
    float defense;
    float speed;
    float bulletSpeed;
    float fireRateCounter;

    // damage
    bool isDead;
    float invulnerabilityDuration;
    float invulnerabilityCounter;

    // player level / exp
    int level;
    float currentExp;
    int skillPoints;

    // upgradeables powerups
    float pickupRadius;
    int bulletLevel;
    float fireRate;

    // input keys
    u8 upKey;
    u8 downKey;
    u8 leftKey;
    u8 rightKey;
    u8 shootKey;

    Player(PlayerType playerType);
    void Move();
    void Shoot();
    void OnExpCollected(float expCollected);
    float GetExpRequiredToLevelUp(int levelToCheck) const;
    bool IsMaxLevel(int levelToCheck) const;
    void OnLevelUp();
    void AddSkillPoints();
    void TakeDamage(float damage, float knockbackForce);
    void Die();

    void Start() override;
    void Update() override;
    void OnCollision(GameObject* collided) override;
    void Destroy() override;

private:
    ParticleSystem dirtParticleSystem;
    ParticleSystem blueBurstParticleSystem;

    void CreateBullet(float direction, bool showParticles = false);


};

