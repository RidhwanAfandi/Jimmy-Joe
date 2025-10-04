#include "GameObject.h"

GameObject::GameObject(GameObjectType gameObjectType)
    : type(gameObjectType),
    pMesh(nullptr),
    scale({ 1.0f, 1.0f }),
    posCurr({ 0.0f, 0.0f }),
    posPrev({ 0.0f, 0.0f }),
    velCurr({ 0.0f, 0.0f }),
    dirCurr(0.0f),
    objectAge(0.0f),
    isActive(true),
    hasAnimations(false),
    checkCollision(true),
    sortingLayer(0),
    boundingBoxXOffset(2.5f),
    boundingBoxYOffset(2.5f)
{
    boundingBox = AABB{ AEVec2{0.0f, 0.0f}, AEVec2{0.0f, 0.0f} };
    AEMtx33Identity(&transform);
}

// Destructor
GameObject::~GameObject()
{
    // Free the mesh
    if (pMesh) 
    {
        pMesh = nullptr;
    }

    // Free all textures
    for (auto& texture : textures) 
    {
        if (texture) 
        {
            texture = nullptr;
        }
    }
    textures.clear();
}

// Virtual function definitions
void GameObject::Start()
{
    // base implementation
}

void GameObject::Update() 
{
    // base implementation
}

void GameObject::OnCollision(GameObject* collided) 
{
    // base implementation
    UNREFERENCED_PARAMETER(collided);
}

void GameObject::PostCollision(GameObject* collided)
{
    // base implementation
    UNREFERENCED_PARAMETER(collided);
}


void GameObject::Destroy() 
{
    // base implementation
}
