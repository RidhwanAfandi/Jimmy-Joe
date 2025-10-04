#include "LoadingManager.h"
#include "AEEngine.h"


LoadingManager::LoadingManager() : loadingProgress(0.0f), maxItems(0.0f)
{
    loadingBar.Init();
    initialized = true;
}


void LoadingManager::Update(float itemsLoaded)
{
    if (!initialized)
    {
        loadingBar.Init();
        initialized = true;
    }
    loadingProgress = itemsLoaded;
    loadingBar.Update(loadingProgress, maxItems);
}


void LoadingManager::Draw()
{
    if (!IsFinishedLoading())
    {
        loadingBar.DrawLoadingBar();
    }
}

void LoadingManager::Exit()
{
    loadingBar.Free();
    initialized = false;
}

bool LoadingManager::IsFinishedLoading() const 
{
    return loadingProgress >= maxItems;
}

