#include "GarlicUp.h"
#include "Garlic.h"
#include "GameObjectManager.h"

Garlic* garlic;

GarlicUp::GarlicUp() : PowerUp(POWERUP_GARLIC)
{
    name = "Garlic";
    description = "Creates an aura around you";
    level = 0;
    maxLevel = 4;
}

void GarlicUp::Init()
{

}

void GarlicUp::Update()
{

    if (!garlic && level > 0)
    {
        GameObject* garlicGameObject = GameObjectManager::GetInstance().CreateOrGetGarlic();
        if (garlicGameObject)
        {
            garlic = dynamic_cast<Garlic*>(garlicGameObject);
        }
    }

}


void GarlicUp::Destroy()
{

}

void GarlicUp::IncreaseLevel()
{
    PowerUp::IncreaseLevel();

    if (garlic && level > 1)
    {
        float newScaleX = garlic->scale.x * 1.5f;
        float newScaleY = garlic->scale.y * 1.5f;

        garlic->scale = { newScaleX, newScaleY };
    }
}
