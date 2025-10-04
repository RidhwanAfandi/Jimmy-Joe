#pragma once

#include <AEEngine.h>

class UISlider {
public:
    UISlider();

    void Init();
    void Update(float currentValue, float maxValue);
    void Free();
    void DrawExpBar();
    void DrawLoadingBar();


private:
    float width, height; // Size of the slider
    float percentageFilled; // Percentage of the slider that is filled
    AEVec2 scale;
    AEMtx33 transform;
    AEGfxVertexList* pMesh;
    AEVec2 posCurr;


    // Helper functions
    void CalculatePercentageFilled(float currentValue, float maxValue);
    void DrawBar(float x, float y, float width, float height, float r, float g, float b);
};
