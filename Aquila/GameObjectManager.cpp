#include "GameObjectManager.h"
#include "Camera.h"
#include "Player.h"
#include "Bullet.h"
#include "Obstacles.h"
#include "Collision.h"
#include "ExpPickup.h"
#include "Enemy.h"
#include "RangeEnemy.h"
#include "EnemyBullet.h"
#include "Garlic.h"
#include "Book.h"


AEGfxVertexList* pMeshSquare;

AEGfxTexture* playerText;
AEGfxTexture* playerDeadText;
AEGfxTexture* obs1Text;
AEGfxTexture* obs2Text;
AEGfxTexture* enemyText;
AEGfxTexture* rangeEnemyText;
AEGfxTexture* enemyBulletText;
AEGfxTexture* bulletText;
AEGfxTexture* expPickUpBlueText;
AEGfxTexture* expPickUpGreenText;
AEGfxTexture* expPickUpRedText;
AEGfxTexture* garlic;

GameObject* GameObjectManager::CreateGameObject(GameObjectType type, bool isActive)
{
    std::unique_ptr<GameObject> obj;

    switch (type) {
    case TYPE_PLAYER:
		obj = std::make_unique<Player>(PLAYER);
		obj->textures.push_back(playerText);
		obj->textures.push_back(playerDeadText);
		break;
    case TYPE_PLAYER1:
        obj = std::make_unique<Player>(PLAYER_1);
        obj->textures.push_back(playerText);
        obj->textures.push_back(playerDeadText);
        break;
    case TYPE_PLAYER2:
        obj = std::make_unique<Player>(PLAYER_2); // Assuming Player2 is also of type Player
        obj->textures.push_back(playerText); // Replace with Player2 textures if different
        obj->textures.push_back(playerDeadText); // Replace with Player2 textures if different
        break;
    case TYPE_OBSTACLES:
        obj = std::make_unique<Obstacles>();
        obj->textures.push_back(obs1Text);
        obj->textures.push_back(obs2Text);
        break;
    case TYPE_ENEMY:
        obj = std::make_unique<Enemy>();
        obj->textures.push_back(enemyText);
        break;
    case TYPE_RANGE_ENEMY:
        obj = std::make_unique<RangeEnemy>();
        obj->textures.push_back(rangeEnemyText);
        break;
    case TYPE_ENEMY_BULLET:
        obj = std::make_unique<EnemyBullet>();
        obj->textures.push_back(enemyBulletText);
        break;
    case TYPE_BULLET:
        obj = std::make_unique<Bullet>();
        obj->textures.push_back(bulletText);
        break;
    case TYPE_EXPPICKUP:
        obj = std::make_unique<ExpPickup>();
        obj->textures.push_back(expPickUpBlueText);
        obj->textures.push_back(expPickUpGreenText);
        obj->textures.push_back(expPickUpRedText);
        break;
    case TYPE_GARLIC:
        obj = std::make_unique<Garlic>();
        obj->textures.push_back(garlic);
        break;
    case TYPE_BOOK:
        obj = std::make_unique<Book>();
        break;
    default:
        return nullptr;
    }

    if (obj)
    {
        obj->isActive = isActive;
        AEMtx33Identity(&obj->transform);
        obj->pMesh = pMeshSquare;
        gGameObjects.push_back(std::move(obj));
    }

    return gGameObjects.back().get();
}


void GameObjectManager::Load()
{
    gGameObjects.reserve(2048);

    playerText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Man_Blue/manBlue_gun.png");
    playerDeadText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Man_Blue/manBlue_dead.png");
    obs1Text = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_129.png");
    obs2Text = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_266.png");
    enemyText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Zombie 1/zoimbie1_hold.png");
    rangeEnemyText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Robot 1/robot1_hold.png");
    enemyBulletText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/enemyBullet.png");
    bulletText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/bullet.png");
    expPickUpBlueText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/exppickup1.png");
    expPickUpGreenText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/exppickup2.png");
    expPickUpRedText = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/exppickup3.png");
    garlic = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/garlicsquare.png");


    AEGfxMeshStart();
    AEGfxTriAdd(
        -0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f
    );

    AEGfxTriAdd(
        0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
        0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
        -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f
    );
    pMeshSquare = AEGfxMeshEnd();
    AE_ASSERT_MESG(pMeshSquare, "Failed to create game object shape!!");
}

void GameObjectManager::Update()
{
    Camera& camera = Camera::GetInstance();
    float camX, camY, camRotation;
    camera.GetPosition(camX, camY);
    camRotation = camera.GetRotation();

    GameObject* thePlayer = GetPlayerGameObject();
    float playerX = thePlayer->posCurr.x;
    float playerY = thePlayer->posCurr.y;

    playerX;
    playerY;

    for (const auto& gameObjectPtr : gGameObjects)
    {
        if (!gameObjectPtr->isActive) continue;

        gameObjectPtr->Update();

        // Transformation matrices
        AEMtx33 trans, rot, scale, rotCam, finalTransform;
        AEMtx33Scale(&scale, gameObjectPtr->scale.x * camera.GetZoom(), gameObjectPtr->scale.y * camera.GetZoom()); // Apply zoom level to scale
        AEMtx33Rot(&rot, gameObjectPtr->dirCurr);
        AEMtx33Trans(&trans, (gameObjectPtr->posCurr.x - camX) * camera.GetZoom(), (gameObjectPtr->posCurr.y - camY) * camera.GetZoom()); // Apply zoom level to translation
        AEMtx33Rot(&rotCam, -camRotation); // Camera rotation

        //// For the player, don't apply camera rotation to the player's rotation, but still apply it to the translation
        //if (gameObjectPtr->type == TYPE_PLAYER || gameObjectPtr->type == TYPE_PLAYER1 || gameObjectPtr->type == TYPE_PLAYER2)
        //{
        //    // Create a temporary translation matrix for the camera rotation
        //    AEMtx33 transCam;
        //    AEMtx33Trans(&transCam, (gameObjectPtr->posCurr.x - camX), (gameObjectPtr->posCurr.y - camY));

        //    // Apply camera rotation to the camera translation
        //    AEMtx33Concat(&trans, &rotCam, &transCam);

        //    // Calculate player's rotation relative to the camera's rotation
        //    AEMtx33 rotPlayer;
        //    AEMtx33Rot(&rotPlayer, gameObjectPtr->dirCurr + camRotation);

        //    // Concatenate the final transform without the camera rotation for the player's rotation
        //    AEMtx33Concat(&finalTransform, &trans, &rotPlayer);
        //    AEMtx33Concat(&finalTransform, &finalTransform, &scale);
        //}


        //else
        //{
            // For other objects, apply camera rotation
            AEMtx33Concat(&finalTransform, &rotCam, &trans);
            AEMtx33Concat(&finalTransform, &finalTransform, &rot);
            AEMtx33Concat(&finalTransform, &finalTransform, &scale);
        //}

        // Use the finalTransform for 
        // 
        // ing
        gameObjectPtr->transform = finalTransform;

        gameObjectPtr->objectAge += static_cast<float>(AEFrameRateControllerGetFrameTime());

        gameObjectPtr->boundingBox.min.x = gameObjectPtr->posCurr.x - (gameObjectPtr->scale.x / gameObjectPtr->boundingBoxXOffset);
        gameObjectPtr->boundingBox.max.x = gameObjectPtr->posCurr.x + (gameObjectPtr->scale.x / gameObjectPtr->boundingBoxXOffset);
        gameObjectPtr->boundingBox.min.y = gameObjectPtr->posCurr.y - (gameObjectPtr->scale.y / gameObjectPtr->boundingBoxYOffset);
        gameObjectPtr->boundingBox.max.y = gameObjectPtr->posCurr.y + (gameObjectPtr->scale.y / gameObjectPtr->boundingBoxYOffset);
    }

    // Collision Check
    for (int i = 0; i < gGameObjects.size(); ++i)
    {
        if (!gGameObjects[i]->isActive) continue;
        if (!gGameObjects[i]->checkCollision) continue;

        for (int j = i + 1; j < gGameObjects.size(); ++j)
        {
            if (!gGameObjects[j]->isActive) continue;
            if (!gGameObjects[j]->checkCollision) continue;

            float firstTimeOfCollision = 0.0f;
            if (CollisionIntersection_RectRect(gGameObjects[i]->boundingBox, gGameObjects[i]->velCurr, gGameObjects[j]->boundingBox, gGameObjects[j]->velCurr, firstTimeOfCollision))
            {
                gGameObjects[i]->OnCollision(gGameObjects[j].get());
                gGameObjects[j]->OnCollision(gGameObjects[i].get());
            }
       }
    }

    for (int i = 0; i < gGameObjects.size(); ++i)
    {
        if (!gGameObjects[i]->isActive) continue;
        if (!gGameObjects[i]->checkCollision) continue;

        for (int j = i + 1; j < gGameObjects.size(); ++j)
        {
            if (!gGameObjects[j]->isActive) continue;
            if (!gGameObjects[j]->checkCollision) continue;

            float firstTimeOfCollision = 0.0f;
            if (CollisionIntersection_RectRect(gGameObjects[i]->boundingBox, gGameObjects[i]->velCurr, gGameObjects[j]->boundingBox, gGameObjects[j]->velCurr, firstTimeOfCollision))
            {
                gGameObjects[i]->PostCollision(gGameObjects[j].get());
                gGameObjects[j]->PostCollision(gGameObjects[i].get());
            }
        }
    }

}

void GameObjectManager::Draw()
{
    std::sort(gGameObjects.begin(), gGameObjects.end(), [](const std::unique_ptr<GameObject>& a, const std::unique_ptr<GameObject>& b) {
        return a->sortingLayer < b->sortingLayer; // Ascending order, lower layers are drawn first
        });

    for (const auto& gameObjectPtr : gGameObjects)
    {
        if (!gameObjectPtr->isActive) continue;

        AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
        AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
        AEGfxSetBlendMode(AE_GFX_BM_BLEND);
        AEGfxSetTransparency(1.0f);

        if (!gameObjectPtr->hasAnimations)
        {
            AEGfxTextureSet(gameObjectPtr->textures[gameObjectPtr->currentTexture], 0, 0);
        }

        AEGfxSetTransform(gameObjectPtr->transform.m);

        if (gameObjectPtr->type == TYPE_GARLIC)
        {
            AEGfxSetTransparency(0.5f);
        }

        AEGfxMeshDraw(gameObjectPtr->pMesh, AE_GFX_MDM_TRIANGLES);
        
        AEGfxSetTransparency(1.0f);
    }
}

void GameObjectManager::Exit()
{
    AEGfxMeshFree(pMeshSquare);
    AEGfxTextureUnload(playerText);
    AEGfxTextureUnload(playerDeadText);
    AEGfxTextureUnload(obs1Text);
    AEGfxTextureUnload(obs2Text);
    AEGfxTextureUnload(enemyText);
    AEGfxTextureUnload(rangeEnemyText);
    AEGfxTextureUnload(enemyBulletText);
    AEGfxTextureUnload(bulletText);
    AEGfxTextureUnload(expPickUpBlueText);
    AEGfxTextureUnload(expPickUpGreenText);
    AEGfxTextureUnload(expPickUpRedText);
    AEGfxTextureUnload(garlic);

    pMeshSquare = nullptr;
    playerText = nullptr;
    playerDeadText = nullptr;
    obs1Text = nullptr;
    obs2Text = nullptr;
    enemyText = nullptr;
    rangeEnemyText = nullptr;
    enemyBulletText = nullptr;
    bulletText = nullptr;
    expPickUpBlueText = nullptr;
    expPickUpGreenText = nullptr;
    expPickUpRedText = nullptr;
    garlic = nullptr;

    for (auto& gameObjectPtr : gGameObjects)
    {
        if (gameObjectPtr)
        {
            gameObjectPtr->Destroy(); // Call the exit function if it exists
        }
    }
    gGameObjects.clear(); // This will then destroy each unique_ptr, which calls the destructor of the pointed-to object
    players.clear();
}

GameObject* GameObjectManager::CreateEnemyBullet()
{
    for (auto& gameObjectPtr : gGameObjects)
    {
        if (gameObjectPtr->type == TYPE_ENEMY_BULLET && !gameObjectPtr->isActive)
        {
            gameObjectPtr->isActive = true;
            return gameObjectPtr.get();
        }
    }

    return CreateGameObject(TYPE_ENEMY_BULLET, true);
}

GameObject* GameObjectManager::CreateOrGetGarlic()
{
    for (auto& gameObjectPtr : gGameObjects)
    {
        if (gameObjectPtr->type == TYPE_GARLIC && !gameObjectPtr->isActive)
        {
            gameObjectPtr->isActive = true;
            return gameObjectPtr.get();
        }
    }
    return CreateGameObject(TYPE_GARLIC, true);
}

GameObject* GameObjectManager::GetOrCreateBullet()
{
    for (auto& gameObjectPtr : gGameObjects)
    {
        if (gameObjectPtr->type == TYPE_BULLET && !gameObjectPtr->isActive)
        {
            gameObjectPtr->isActive = true;
            return gameObjectPtr.get();
        }
    }

    return CreateGameObject(TYPE_BULLET, true);
}

void GameObjectManager::SetPlayerGameObject(Player* newPlayer)
{
    if (newPlayer != nullptr) {
        players.push_back(newPlayer);
        player = newPlayer;
    }
    else {
		player = nullptr;
    }
}

Player* GameObjectManager::GetPlayerGameObject()
{
    return player;
}


Player* GameObjectManager::GetPlayerGameObjectByIndex(size_t index) {
    if (index < players.size()) {
        return players[index];
    }
    return nullptr; // or throw an exception
}

GameObject* GameObjectManager::GetOrCreateExpPickup()
{
    for (auto& gameObjectPtr : gGameObjects)
    {
        if (gameObjectPtr->type == TYPE_EXPPICKUP && !gameObjectPtr->isActive)
        {
            gameObjectPtr->isActive = true;
            return gameObjectPtr.get();
        }
    }
    return CreateGameObject(TYPE_EXPPICKUP);
}