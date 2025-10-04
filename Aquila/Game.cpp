#include <iostream>
#include "Game.h"
#include "GameObjectManager.h"
#include "Player.h"
#include "Camera.h"
#include "Collision.h"
#include "Enemy.h"
#include "Tiles.h"
#include "LoadingManager.h"
#include "UIManager.h"
#include "PowerUpManager.h"
#include "EnemySpawn.h"
#include "ExpSpawnerManager.h"
#include "GameStateManager.h"
#include "GameState_Leaderboard.h"

Player* player;

// UI
UISlider expBar;
TileMap& tileMap = TileMap::GetInstance();

bool tileEditor = false;

float loadingProgress = 0.0f;

/// <summary>
/// Quick and dirty implementation of pause feature, feel free to optimize further -yy
/// </summary>
#include "PauseMenu.h"

/// <summary>
/// For fading you lose text
/// </summary>
namespace {
	float fadeDuration;
	float elapsedTimeSinceDeath;
	float currentAlpha;
	bool startFading;
}

namespace {
	AEGfxTexture* pauseButtonTexture;

	void PauseOnClick() {
		paused = true;
	}

	Button pauseButton;
}

bool Game_Load()
{
	static float elapsedTime = 0.0f;
	const float totalLoadingTime = 0.4f;
	static bool isInitialized = false;

	// fix camera
	Camera& camera = Camera::GetInstance();
	camera.SetPosition(0.0f, 0.0f);
	camera.Update();

	// Initialize loading parameters only once
	if (!isInitialized)
	{
		LoadingManager::GetInstance().maxItems = 100.0f; 
	}

	// Simulate loading progress
	elapsedTime += static_cast<float>(AEFrameRateControllerGetFrameTime());
	float simulatedItemsLoaded = (elapsedTime / totalLoadingTime) * LoadingManager::GetInstance().maxItems;

	if (simulatedItemsLoaded > LoadingManager::GetInstance().maxItems)
	{
		simulatedItemsLoaded = LoadingManager::GetInstance().maxItems;
	}

	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);
	UIManager::GetInstance().PrintLoadingText();
	LoadingManager::GetInstance().Update(simulatedItemsLoaded);
	LoadingManager::GetInstance().Draw();

	if (elapsedTime >= totalLoadingTime)
	{

		elapsedTime = 0.0f;
		isInitialized = false;
		return true;
	}

	return false; 
}


void Game_Start()
{
	tileMap.LoadTextures();
	tileMap.LoadFromFile("Assets/map.dat");
	GameObjectManager::GetInstance().Load();

	pauseButtonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonPause_grey.png");
	InitPauseMenu();
	pauseButton = InitButton(740.f, 360.f, 70.f, 70.f, pauseButtonTexture, PauseOnClick, CIRCLE);

	PowerUpManager::GetInstance().Init();

	// Create the player
	player = static_cast<Player*>(GameObjectManager::GetInstance().CreateGameObject(TYPE_PLAYER, true));
	player->scale = { 100.0f, 100.0f };
	player->Start();

	expBar.Init();

	// Create the walls
	for (int i = 0; i < 5; ++i)
	{
		GameObject* wall = GameObjectManager::GetInstance().CreateGameObject(TYPE_OBSTACLES, true);
		if (wall != nullptr) 
		{
			wall->scale = { 100.0f, 100.0f };
			wall->posCurr = { 100.0f * i * 2, 100.0f };
		}
	}

	currentScore = 0;

	// Text fade init
	fadeDuration = 1.5f;
	elapsedTimeSinceDeath = 0.0f;
	currentAlpha = 1.0f;
	startFading = false;

}

void Game_Update()
{
	// Need to change it to when you press escape, pause game and open pause menu
	if (AEInputCheckTriggered(AEVK_ESCAPE) && !player->isDead)
	{
		paused = true;
	}

	//if (player->isDead)
	//{
	//	if (AEInputCheckTriggered(AEVK_SPACE))
	//	{
	//		gGameStateNext = GS_RESTART;
	//	}
	//}

	if (AEInputCheckTriggered(AEVK_L))
	{
		player->OnExpCollected(20.0f);
	}

	if(UIManager::GetInstance().powerUpSelectionOpen || paused)
	{
		tileMap.Render();
		return;
	}

#ifdef  _DEBUG


	if(AEInputCheckTriggered(AEVK_F1))tileEditor = !tileEditor;
	if(tileEditor)tileMap.Tile_Editor();

#endif

	tileMap.Render();


	expBar.Update(player->currentExp, player->GetExpRequiredToLevelUp(player->level));

	// Update game objects
	SpawnEnemy();

	GameObjectManager::GetInstance().Update();
	PowerUpManager::GetInstance().Update();
	UIManager::GetInstance().Update();

	UpdateButton(&pauseButton);


	Camera& camera = Camera::GetInstance();
	camera.SetPosition(static_cast<float>(player->posCurr.x), static_cast<float>(player->posCurr.y));
	camera.Update();
}


void Game_Draw() 
{
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	// Draw Game Objects
	GameObjectManager::GetInstance().Draw();
	expBar.DrawExpBar();

	
	UIManager::GetInstance().PrintPlayerLevel(player->level);
	UIManager::GetInstance().DrawSkillButtons();

	DrawButton(&pauseButton);

	std::string score = "SCORE: " + std::to_string(currentScore);

	AEGfxPrint(UIManager::GetInstance().GetFont(), score.c_str(), -0.98f, 0.85f, 0.5f, 0.f, 0.f, 0.f, 1.f);

	if (player->isDead)
	{
		// Accumulate elapsed time since the player died
		elapsedTimeSinceDeath += AEFrameRateControllerGetFrameTime();

		if (startFading) {

			if (elapsedTimeSinceDeath > fadeDuration) {
				submitScore = true;
				gGameStateNext = GS_LEADERBOARD;
			}
			else {
				float fadeFactor = elapsedTimeSinceDeath / fadeDuration;
				currentAlpha = 1.0f - fadeFactor;

				// Clamp the alpha value to ensure it's between 0 and 1
				currentAlpha = (currentAlpha < 0.0f) ? 0.0f : currentAlpha;
			}
		}
		else if (elapsedTimeSinceDeath > fadeDuration) {
			startFading = true;
			elapsedTimeSinceDeath = 0;
			float fadeFactor = elapsedTimeSinceDeath / fadeDuration;
			currentAlpha = 1.0f - fadeFactor;

			// Clamp the alpha value to ensure it's between 0 and 1
			currentAlpha = (currentAlpha < 0.0f) ? 0.0f : currentAlpha;
		}

		// Use the updated alpha to render the "YOU LOSE!" text
		AEGfxPrint(UIManager::GetInstance().GetFont(), "YOU LOSE!", -0.45f, 0.f, 2.f, 0.f, 0.f, 0.f, currentAlpha);
	}

}

void Game_Exit()
{
	GameObjectManager::GetInstance().Exit();
	ExpSpawnerManager::GetInstance().Free();
	PowerUpManager::GetInstance().Exit();
	UIManager::GetInstance().Exit();
	LoadingManager::GetInstance().Exit();
	expBar.Free();

	paused = false;
	PauseExit();

	tileMap.Unload();
	AEGfxTextureUnload(pauseButtonTexture);
	FreeButton(&pauseButton);
}