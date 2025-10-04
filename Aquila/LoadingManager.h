#pragma once

#include "UISlider.h"

class LoadingManager {
public:
    static LoadingManager& GetInstance()
    {
        static LoadingManager instance;
        return instance;
    }

    float loadingProgress;
    float maxItems;

    void Update(float itemsLoaded);
    void Draw();
    void Exit();
    bool IsFinishedLoading() const;

private:
    LoadingManager();
    LoadingManager(const LoadingManager&) = delete;
    LoadingManager& operator=(const LoadingManager&) = delete;

    UISlider loadingBar;
    bool initialized = false;
};

