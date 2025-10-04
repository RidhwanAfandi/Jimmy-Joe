#include <AEEngine.h>
#include <cmath> 
#include "Player.h"
#include "Collision.h"
#include "GameObjectManager.h"
#include "Bullet.h"
#include "UIManager.h"
#include "BulletUp.h"
#include "PowerUpManager.h"
#include "Tiles.h"

#include "SoundManager.h"

// Assuming PI is defined correctly
#ifndef PI
#define PI 3.14159265f
#endif

// dirt color
const u32 BROWN_COLOR = 0xFF9B7653;


Player::Player(PlayerType playerType)
    : GameObject(playerType == PLAYER_1 ? TYPE_PLAYER1 : playerType == PLAYER_2 ? TYPE_PLAYER2 : TYPE_PLAYER),
    hp(100),
    isDead(false),
    stamina(100),
    attackPower(10),
    defense(5),
    speed(300.0f),
    bulletSpeed(1500.0f),
    invulnerabilityDuration(1.0f),
    invulnerabilityCounter(0.0f),
    level(1),
    currentExp(10.0f),
    pickupRadius(100.0f),
    bulletLevel(1),
    fireRate(0.4f),
    fireRateCounter(0.0f),
    skillPoints(0),
    dirtParticleSystem(100, { 0.0f, 0.0f }, 100.0f, 0.3f, BROWN_COLOR, { 10.0f, 10.0f }),
    blueBurstParticleSystem(50, { 0.0f, 0.0f }, 400.0f, 0.4f, 0xFF0096FF, { 3.0f, 3.0f })
{
    if (playerType == PLAYER_1 || playerType == PLAYER)
    {
        posCurr = { -100.0f, 0.0f }; // Starting position for player 1
        upKey = AEVK_W;
        downKey = AEVK_S;
        leftKey = AEVK_A;
        rightKey = AEVK_D;
        shootKey = AEVK_SPACE;
    }
    else // PLAYER_2
    {
        posCurr = { 100.0f, 0.0f }; // Starting position for player 2
        upKey = AEVK_UP;
        downKey = AEVK_DOWN;
        leftKey = AEVK_LEFT;
        rightKey = AEVK_RIGHT;
        shootKey = AEVK_RETURN;
    }

    sortingLayer = 4;
}




void Player::Shoot()
{
    if (fireRateCounter <= 0.0f)
    {
        float direction = dirCurr;
        float sideAngleOffset = PI / 90;
        float angleOffset = PI / 12;
        switch (bulletLevel)
        {
        case 1:
            CreateBullet(direction, true);
            break;
        case 2:
        {
            CreateBullet(direction - sideAngleOffset); 
            CreateBullet(direction + sideAngleOffset);
        }
            break;
        case 3:
            CreateBullet(direction, true);
            CreateBullet(direction + angleOffset);
            CreateBullet(direction - angleOffset);
            break;
        case 4:
            CreateBullet(direction, true);
            CreateBullet(direction + angleOffset);
            CreateBullet(direction - angleOffset);
            CreateBullet(direction + 2 * angleOffset);
            CreateBullet(direction - 2 * angleOffset);
            break;
        default:
            break;
        }

        fireRateCounter = fireRate;
    }
}

void Player::CreateBullet(float direction, bool showParticles)
{
    Bullet* bullet = static_cast<Bullet*>(GameObjectManager::GetInstance().GetOrCreateBullet());
    AEVec2 bulletScale = { 50.0f, 5.0f };

    float perpDirection = direction + PI / 2; // This will create a perpendicular direction
    AEVec2 offset = { cos(perpDirection), sin(perpDirection) };
    AEVec2 newPosition = { posCurr.x + offset.x, posCurr.y + offset.y };

    bullet->Init(this, bulletSpeed, newPosition, direction, bulletScale);
    bullet->showParticles = showParticles;
    bullet->Start();
}

void Player::OnExpCollected(float expCollected)
{
    if (IsMaxLevel(level))
    {
        currentExp = 0.0f;
        return;
    }

    // if use remove later
    currentExp += expCollected;
    float expNeededToLevelUp = GetExpRequiredToLevelUp(level);

    if (currentExp >= expNeededToLevelUp)
    {
        currentExp -= expNeededToLevelUp;
        OnLevelUp();
    }

}

void Player::Move()
{
    const float movementSpeed = this->speed; // Movement speed per frame
    AEVec2 moveDirection = { 0.0f, 0.0f };
    float newX = posCurr.x;
    float newY = posCurr.y;

    bool up = AEInputCheckCurr(upKey);
    bool down = AEInputCheckCurr(downKey);
    bool left = AEInputCheckCurr(leftKey);
    bool right = AEInputCheckCurr(rightKey);

    if (up || down || left || right) {
        // Calculate direction based on key combinations
        AEVec2 inputDir = { 0,0 };
        if (up && right) inputDir = { cos(PI / 4), sin(PI / 4) };        // Top Right
        else if (right && down) inputDir = { cos(-PI / 4), sin(-PI / 4) }; // Bottom Right
        else if (down && left) inputDir = { cos(-3 * PI / 4), sin(-3 * PI / 4) }; // Bottom Left
        else if (left && up) inputDir = { cos(3 * PI / 4), sin(3 * PI / 4) }; // Top Left
        else if (right) inputDir = { cos(0.f), sin(0.f) };            // Right
        else if (left) inputDir = { cos(PI), sin(PI) };            // Left
        else if (up) inputDir = { cos(PI / 2), sin(PI / 2) };          // Up
        else if (down) inputDir = { cos(-PI / 2), sin(-PI / 2) };       // Down

        // Adjust the player's direction relative to the camera's rotation
        Camera& camera = Camera::GetInstance();
        float camRotation = camera.GetRotation();
        AEVec2 rotatedDir = {
            inputDir.x * cos(camRotation) - inputDir.y * sin(camRotation),
            inputDir.x * sin(camRotation) + inputDir.y * cos(camRotation)
        };

        dirCurr = atan2(rotatedDir.y, rotatedDir.x);


        // Update velocity and position based on direction
        float cosAngle = cos(dirCurr);
        float sinAngle = sin(dirCurr);
        velCurr.x = cosAngle * movementSpeed;
        velCurr.y = sinAngle * movementSpeed;
    }
    else
    {
		velCurr.x = 0;
		velCurr.y = 0;
	}

    newX += velCurr.x * static_cast<float>(AEFrameRateControllerGetFrameTime());
    newY += velCurr.y * static_cast<float>(AEFrameRateControllerGetFrameTime());


    bool collisionX = false, collisionY = false;
    float timeOfFirstCollision;
    for (auto& gameObject : GameObjectManager::GetInstance().GetAllGameObjects())
    {
        if (!gameObject->isActive) continue;
        if (gameObject->type == TYPE_OBSTACLES && gameObject->checkCollision)
        {
            AABB predictedBoxX = boundingBox;
            predictedBoxX.min.x += newX - posCurr.x;
            predictedBoxX.max.x += newX - posCurr.x;
            if (CollisionIntersection_RectRect(predictedBoxX, { moveDirection.x, 0 }, gameObject->boundingBox, { 0, 0 }, timeOfFirstCollision))
            {
                collisionX = true;
            }
            AABB predictedBoxY = boundingBox;
            predictedBoxY.min.y += newY - posCurr.y;
            predictedBoxY.max.y += newY - posCurr.y;
            if (CollisionIntersection_RectRect(predictedBoxY, { 0, moveDirection.y }, gameObject->boundingBox, { 0, 0 }, timeOfFirstCollision))
            {
                collisionY = true;
            }
        }
    }


    // Check for collision with walls
    TileMap& tileMap = TileMap::GetInstance();
    bool flagX = tileMap.CheckWallCollisionX(*this);
    bool flagY = tileMap.CheckWallCollisionY(*this);
    if (flagX)
	{
		collisionX = true;
	}
    if (flagY)
    {
        collisionY = true;
    }

    if (!collisionX)
    {
        posCurr.x = newX;
    }
    if (!collisionY)
    {
        posCurr.y = newY;
    }

    // PARTICLES
    dirtParticleSystem.SetEmitterPosition(posCurr);
    dirtParticleSystem.SetParticleSize({ 3.0f, 3.0f });
    dirtParticleSystem.EnableEmission(up || down || left || right);
    dirtParticleSystem.SetEmitRate(15.0f);
}

void Player::Start()
{
    GameObjectManager::GetInstance().SetPlayerGameObject(this);
}

void Player::Update()
{
    if (isDead) return;

    invulnerabilityCounter += static_cast<float>(AEFrameRateControllerGetFrameTime());
    if (fireRateCounter > 0)
    {
        fireRateCounter -= static_cast<float>(AEFrameRateControllerGetFrameTime());
    }

    Move();

    if (AEInputCheckCurr(shootKey) && fireRateCounter <= 0.0f)
    {
        Shoot();
        PlayAudio(P_Shoot);
    }

    // Update particles
    dirtParticleSystem.Update(static_cast<float>(AEFrameRateControllerGetFrameTime()));
    dirtParticleSystem.Render();

    blueBurstParticleSystem.Update(static_cast<float>(AEFrameRateControllerGetFrameTime()));
    blueBurstParticleSystem.Render();
}


// check if collided with enemy
void Player::OnCollision(GameObject* collided)
{
    if (collided->type == TYPE_ENEMY)
    {

    }

    if (collided->type == TYPE_EXPPICKUP)
    {

    }

}

void Player::Destroy()
{
    GameObject::Destroy();
    dirtParticleSystem.~ParticleSystem();
    blueBurstParticleSystem.~ParticleSystem();
    GameObjectManager::GetInstance().SetPlayerGameObject(nullptr);
}

float Player::GetExpRequiredToLevelUp(int levelToCheck) const
{
    return static_cast<float>(PlayerLevelExpList::expList[static_cast<size_t>(levelToCheck - 1)]);
}

bool Player::IsMaxLevel(int levelToCheck) const
{
    return levelToCheck > PlayerLevelExpList::expList.size() - 1;
}

void Player::AddSkillPoints()
{
    skillPoints++;
}

void Player::OnLevelUp()
{
    level++;

    float direction = 0.0f;
    float spread = 2 * PI;
    blueBurstParticleSystem.SetEmitterPosition(posCurr);
    blueBurstParticleSystem.EmitBurst(posCurr, 50, direction, spread);
    
    AddSkillPoints();
}

void Player::TakeDamage(float damage, float knockbackForce)
{
    if (invulnerabilityCounter < invulnerabilityDuration) return;
    if (isDead) return;

    hp -= damage;
    posCurr.x += knockbackForce;
    posCurr.y += knockbackForce;

    if (hp <= 0)
    {
        Die();
    }
    invulnerabilityCounter = 0.0f;
    printf("Player Health: %f\n", hp);
}

void Player::Die()
{
    currentTexture = 1;
    isDead = true;

    // temporary for fun, replace when ernest finishes his audio manager
    AEAudioGroup audio_group = AEAudioCreateGroup();

    AEAudio noob = AEAudioLoadSound("Assets/kenney_audio/loser.ogg");

    AEAudioPlay(noob, audio_group, 1.f, 1.f, 0);
}
