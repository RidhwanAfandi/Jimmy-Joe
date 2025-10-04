#pragma once

#include <AEEngine.h>
#include <vector>
#include <memory>

#include "GameObject.h"

class Player;

class GameObjectManager 
{
private:
    Player* player = nullptr;
    std::vector<Player*> players;
    const size_t bulletPoolSize = 100; // adjust if need more
    GameObjectManager() {}; 
    // Preventing copying and assignment
    GameObjectManager(const GameObjectManager&) = delete;
    GameObjectManager& operator=(const GameObjectManager&) = delete;

public:
    std::vector<std::unique_ptr<GameObject>> gGameObjects;
    static GameObjectManager& GetInstance() 
    {
        static GameObjectManager instance; // Guaranteed to be destroyed and instantiated on first use
        return instance;
    }
    // Function to create and add a game object to the vector
    GameObject* CreateGameObject(GameObjectType type, bool isActive = true);
    GameObject* CreateEnemyBullet();
    GameObject* GetOrCreateBullet();
    GameObject* GetOrCreateExpPickup();
    GameObject* CreateOrGetGarlic();
    void SetPlayerGameObject(Player* newPlayer);
    Player* GetPlayerGameObject();
    Player* GetPlayerGameObjectByIndex(size_t index);
    void Load();
    void Update();
    void Draw();
    void Exit();
    std::vector< std::unique_ptr<GameObject>>& GetAllGameObjects() { return gGameObjects; }

};