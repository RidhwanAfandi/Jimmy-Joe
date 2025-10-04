#include "Bullet.h"
#include "Camera.h"


#include "Bullet.h"


Bullet::Bullet()
    : GameObject(TYPE_BULLET),
    player(nullptr),
    sparkParticleSystem(100, posCurr, 500.0f, 0.15f, 0xFFFFA500, { 2.0f, 2.0f })
{
    scale = { 50.0f, 5.0f };
    sortingLayer = 2;
}


void Bullet::Init(Player* _player, float _speed, const AEVec2& pos, float dir, const AEVec2& _scale)
{
    this->player = _player;
    this->speed = _speed;
    this->posCurr = pos;
    this->dirCurr = dir;
    this->scale = _scale;
}



void Bullet::Start()
{
    objectAge = 0.0f;

    float gunTipOffsetX = 60.0f;
    float gunTipOffsetY = -22.5f;

    float adjustedDirection = dirCurr;

    float cosDir = cos(adjustedDirection);
    float sinDir = sin(adjustedDirection);

    float rotatedGunTipOffsetX = cosDir * gunTipOffsetX - sinDir * gunTipOffsetY;
    float rotatedGunTipOffsetY = sinDir * gunTipOffsetX + cosDir * gunTipOffsetY;

    posCurr.x += rotatedGunTipOffsetX;
    posCurr.y += rotatedGunTipOffsetY;


    dirCurr = adjustedDirection;

    isActive = true;

    velCurr.x = cos(dirCurr) * speed;
    velCurr.y = sin(dirCurr) * speed;
    

    float burstDirection = dirCurr; 
    float burstSpread = PI / 4;

    AEVec2 adjustedPosForParticles = {
        posCurr.x + player->velCurr.x * -0.035f,
        posCurr.y + player->velCurr.y * -0.035f
    };

    if (player->velCurr.x == 0 && player->velCurr.y == 0)
    {
        float offsetDistance = -35.0f;
        AEVec2 offsetDirection = { cos(burstDirection), sin(burstDirection) };

        adjustedPosForParticles = {
            posCurr.x + offsetDirection.x * offsetDistance,
            posCurr.y + offsetDirection.y * offsetDistance
        };

    }

    if (showParticles)
    {
        sparkParticleSystem.SetDuration(0.15f);
        sparkParticleSystem.EmitBurst(adjustedPosForParticles, 15, burstDirection, burstSpread);
    }

}

void Bullet::Update()
{
    posCurr.x += static_cast<f32>(velCurr.x * AEFrameRateControllerGetFrameTime());
    posCurr.y += static_cast<f32>(velCurr.y * AEFrameRateControllerGetFrameTime());

    // Update particle system
    sparkParticleSystem.Update(static_cast<float>(AEFrameRateControllerGetFrameTime()));
    sparkParticleSystem.Render();


    // Increase age of the bullet every frame
    objectAge += static_cast<float>(AEFrameRateControllerGetFrameTime());
    // Deactivate the bullet if it exceeds its lifespan
    if (objectAge >= bulletLifespan)
    {
        Deactivate();
    }

}

void Bullet::OnCollision(GameObject* collided) 
{
    if (collided->type == TYPE_OBSTACLES)
    {
        Deactivate();
        collided->Destroy();
    }
}

void Bullet::Deactivate()
{
    isActive = false;
    sparkParticleSystem.ForceStop();
}

void Bullet::Destroy()
{
    GameObject::Destroy();
    sparkParticleSystem.~ParticleSystem();
}


void Bullet::SetValues(Player* playerToSet, float bulletSpeed)
{
    this->player = playerToSet;
    this->speed = bulletSpeed;
}

void Bullet::SetPosition(const AEVec2& newPosition)
{
    posCurr = newPosition;
}

void Bullet::SetDirection(float newDirection)
{
    dirCurr = newDirection;
}
