#pragma once

#include <AEEngine.h>
#include <vector>

enum GameObjectType
{
    TYPE_PLAYER,
    TYPE_PLAYER1,
    TYPE_PLAYER2,
    TYPE_OBSTACLES,
    TYPE_ENEMY,
    TYPE_RANGE_ENEMY,
    TYPE_BULLET,
    TYPE_ENEMY_BULLET,
    TYPE_EXPPICKUP,
    TYPE_GARLIC,
    TYPE_BOOK
};

struct AABB
{
    AEVec2 min;
    AEVec2 max;
};

class GameObject
{
public:
    GameObjectType type;
    AEGfxVertexList* pMesh; // Pointer to the mesh
    std::vector<AEGfxTexture*> textures; // Pointer to the texture
    int currentTexture = 0;

    AEVec2 scale;
    AEVec2 posCurr; // object current position
    AEVec2 posPrev; // object previous position -> it's the position calculated in the previous loop
    AEVec2 velCurr; // object current velocity
    float dirCurr; // object current direction
    AABB boundingBox; // object bounding box that encapsulates the object
    AEMtx33 transform; // object transformation matrix: Each frame, calculate the object instance's transformation matrix and save it here
    bool isActive;
    bool hasAnimations;
    float objectAge;
    bool checkCollision;

    int sortingLayer;
    float boundingBoxXOffset;
    float boundingBoxYOffset;
     
    // Constructor declaration
    GameObject(GameObjectType gameObjectType);
    ~GameObject();

    // Virtual functions
    virtual void Start();
    virtual void Update();
    virtual void OnCollision(GameObject* collided);
    virtual void PostCollision(GameObject* collided);
    virtual void Destroy();
};
