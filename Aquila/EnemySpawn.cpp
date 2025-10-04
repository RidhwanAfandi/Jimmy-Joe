
#include "EnemySpawn.h"
#include <cstdlib>

float time{ 0.f };
float bossTimer{ 0.f };
float bossTime{ 120.f };

const int maxSpawn = 100;
int spawnNum = 0;

void SpawnEnemy() {
	
	if(spawnNum <= maxSpawn)
	{
		time += static_cast<float>(AEFrameRateControllerGetFrameTime());
		// Spawn Normal Mobs every second.	
		if (time >= 1.f) {
			time = 0.f;
			int spawnType = rand() % 10 + 1;
			if (spawnType % 2 == 0) {
				SpawnEnemy(TYPE_NORMAL);
			}
			else {
				RangeEnemySpawn(TYPE_RANGE);
			}
			++spawnNum;
		}
	}

	bossTimer += static_cast<float>(AEFrameRateControllerGetFrameTime());
	// Spawn Boss Mob
	if (bossTimer >= bossTime) {
		bossTime *= 2;
		bossTimer = 0.f;
		SpawnEnemy(TYPE_ELITE);
	}
}