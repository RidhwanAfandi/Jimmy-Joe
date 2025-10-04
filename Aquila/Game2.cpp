#include <iostream>
#include "Game2.h"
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

Player* player1;
Player* player2;

// UI
UISlider expBar2;
TileMap& tileMap2 = TileMap::GetInstance();

bool tileEditor2 = false;

float loadingProgress2 = 0.0f;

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

bool Game2_Load()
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


void Game2_Start()
{
	tileMap2.LoadTextures();
	tileMap2.LoadFromFile("Assets/map2.dat");
	GameObjectManager::GetInstance().Load();

	pauseButtonTexture = AEGfxTextureLoad("Assets/kenney_UI/PNG/buttonPause_grey.png");
	InitPauseMenu();
	pauseButton = InitButton(740.f, 360.f, 70.f, 70.f, pauseButtonTexture, PauseOnClick, CIRCLE);

	PowerUpManager::GetInstance().Init();

	// Create the player1
	player1 = static_cast<Player*>(GameObjectManager::GetInstance().CreateGameObject(TYPE_PLAYER1, true));
	player1->scale = { 100.0f, 100.0f };
	player1->Start();

	//create second player1
	player2 = static_cast<Player*>(GameObjectManager::GetInstance().CreateGameObject(TYPE_PLAYER2, true));
	player2->scale = { 100.0f, 100.0f };
	player2->Start();
	expBar2.Init();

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

void Game2_Update()
{
	// Need to change it to when you press escape, pause game and open pause menu
	if (AEInputCheckTriggered(AEVK_ESCAPE) && !player1->isDead)
	{
		paused = true;
	}

	//if (player1->isDead)
	//{
	//	if (AEInputCheckTriggered(AEVK_SPACE))
	//	{
	//		gGameStateNext = GS_RESTART;
	//	}
	//}

	if (AEInputCheckTriggered(AEVK_L))
	{
		player1->OnExpCollected(20.0f);
	}

	if (UIManager::GetInstance().powerUpSelectionOpen || paused)
	{
		tileMap2.Render();
		return;
	}

#ifdef  _DEBUG


	if (AEInputCheckTriggered(AEVK_F1))tileEditor2 = !tileEditor2;
	if (tileEditor2)tileMap2.Tile_Editor();

#endif

	tileMap2.Render();


	expBar2.Update(player1->currentExp, player1->GetExpRequiredToLevelUp(player1->level));
	expBar2.Update(player2->currentExp, player2->GetExpRequiredToLevelUp(player2->level));

	// Update game objects
	SpawnEnemy();

	GameObjectManager::GetInstance().Update();
	PowerUpManager::GetInstance().Update();
	UIManager::GetInstance().Update();

	UpdateButton(&pauseButton);


	Camera& camera = Camera::GetInstance();
	//camera.SetPosition(static_cast<float>(player1->posCurr.x), static_cast<float>(player1->posCurr.y));
	// check if playears are alive
	bool player1Alive = !player1->isDead;
	bool player2Alive = !player2->isDead;
	if (player1Alive && player2Alive)
	{
		//set camera pos to the middle of 2 player1s
		camera.SetPosition((player1->posCurr.x + player2->posCurr.x) / 2, (player1->posCurr.y + player2->posCurr.y) / 2);
		// set zoom to the distance between 2 player1s
		float distance = distancePlayers(player1->posCurr, player2->posCurr);
		float zoom = 1.0f / (distance / 400.f);

		// Clamp the zoom value between 0.5f and 1.0f
		zoom = AEClamp(zoom, 0.5f, 1.0f);

		camera.SetZoom(zoom);

		camera.Update();
	}
	else if (player2Alive)
	{
		camera.SetPosition(player2->posCurr.x, player2->posCurr.y);
		camera.SetZoom(1.0f);
		camera.Update();
	}
	else if (player1Alive)
	{
		camera.SetPosition(player1->posCurr.x, player1->posCurr.y);
		camera.SetZoom(1.0f);
		camera.Update();
	}
}


void Game2_Draw() 
{
	AEGfxSetBackgroundColor(0.0f, 0.0f, 0.0f);

	// Draw Game Objects
	GameObjectManager::GetInstance().Draw();
	expBar2.DrawExpBar();

	
	UIManager::GetInstance().PrintPlayerLevel(player1->level);
	UIManager::GetInstance().DrawSkillButtons();

	DrawButton(&pauseButton);

	std::string score = "SCORE: " + std::to_string(currentScore);

	AEGfxPrint(UIManager::GetInstance().GetFont(), score.c_str(), -0.98f, 0.85f, 0.5f, 0.f, 0.f, 0.f, 1.f);

	if (player2->isDead && player1->isDead)
	{
		// Accumulate elapsed time since the player1 died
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

void Game2_Exit()
{
	GameObjectManager::GetInstance().Exit();
	ExpSpawnerManager::GetInstance().Free();
	PowerUpManager::GetInstance().Exit();
	UIManager::GetInstance().Exit();
	LoadingManager::GetInstance().Exit();
	expBar2.Free();

	paused = false;
	PauseExit();

	tileMap2.Unload();
	AEGfxTextureUnload(pauseButtonTexture);
	FreeButton(&pauseButton);
}




float distancePlayers(AEVec2 pos1, AEVec2 pos2)
{
	//pythagoras
	return sqrt(pow(pos1.x - pos2.x, 2) + pow(pos1.y - pos2.y, 2));
}

