#include "UISlider.h"
#include "AEGraphics.h"

UISlider::UISlider()
    : width(0.0f), height(35.0f), percentageFilled(0.0f), 
    scale({0.0f, 0.0f}), pMesh(nullptr), posCurr({0.0f, 0.0f}), transform({0.0f, 0.0f})
{
}


void UISlider::Free() 
{
    if (pMesh)
    {
        AEGfxMeshFree(pMesh);
        pMesh = nullptr;
    }
}

void UISlider::Init()
{
    AEMtx33Identity(&transform);

    // Initialize mesh and texture here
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

    pMesh = AEGfxMeshEnd();
    AE_ASSERT_MESG(pMesh, "Failed to create game object shape!!");
}

void UISlider::Update(float currentValue, float maxValue) 
{
    CalculatePercentageFilled(currentValue, maxValue);
}

void UISlider::DrawExpBar()
{
    // Set the position and size of the EXP bar
    float screenWidth = static_cast<float>(AEGfxGetWindowWidth());
    //float screenHeight = static_cast<float>(AEGfxGetWindowHeight());
    float expBarWidth = screenWidth; // EXP bar width is 80% of screen width
    float expBarHeight = 25.0f; // Height of the EXP bar
    float expBarX = (screenWidth - expBarWidth) / 2; // Center the bar on the screen width
    float expBarY = 875.0f; // Position the bar 10 pixels from the top of the screen

    // Background (Yellow bar)
    DrawBar(expBarX, expBarY, expBarWidth, expBarHeight, 1.0f, 1.0f, 0.0f); // Yellow color

    // Black Unfilled Bar (slightly smaller width to create a border effect)
    float borderSize = expBarHeight * 0.1f; // Border size is 10% of EXP bar height
    float blackBarWidth = expBarWidth - borderSize * 2;
    float blackBarHeight = expBarHeight - borderSize * 2;
    float blackBarX = expBarX + borderSize;
    float blackBarY = expBarY + borderSize;
    DrawBar(blackBarX, blackBarY, blackBarWidth, blackBarHeight, 0.0f, 0.0f, 0.0f); // Black color

    // Blue Filled Bar (width based on the percentage filled)
    float gapSize = 2.0f; // The size of the gap between the fill and the background
    float filledBarWidth = (blackBarWidth - gapSize * 2) * percentageFilled;
    float filledBarHeight = blackBarHeight - gapSize * 2;
    float filledBarX = blackBarX + gapSize;
    float filledBarY = blackBarY + gapSize + 0.2f;
    DrawBar(filledBarX, filledBarY, filledBarWidth, filledBarHeight, 0.0f, 0.0f, 1.0f); // Blue color
}

void UISlider::DrawLoadingBar()
{
    float screenWidth = static_cast<float>(AEGfxGetWindowWidth());
    float screenHeight = static_cast<float>(AEGfxGetWindowHeight());

    // Set the size of the loading bar
    float loadingBarWidth = screenWidth * 0.8f; // 80% of the screen width
    float loadingBarHeight = 35.0f; // Arbitrary height for the loading bar

    // Set the position of the loading bar to be in the middle of the screen
    float barYOffset = -50.0f;
    float loadingBarX = (screenWidth - loadingBarWidth) / 2;
    float loadingBarY = (screenHeight - loadingBarHeight) / 2 + barYOffset;

    // Draw the background bar (black)
    DrawBar(loadingBarX, loadingBarY, loadingBarWidth, loadingBarHeight, 0.505f, 0.521f, 0.537f); // gray color

    // Calculate the width of the filled portion of the bar (green)
    float filledBarWidth = loadingBarWidth * percentageFilled;

    // Draw the filled bar (green)
    DrawBar(loadingBarX, loadingBarY, filledBarWidth, loadingBarHeight, 0.0f, 1.0f, 0.0f); // Green color
}


void UISlider::DrawBar(float x, float y, float barWidth, float barHeight, float r, float g, float b)
{
    // Create a scale matrix that scales according to width and height
    AEMtx33 scaleMatrix;
    AEMtx33Scale(&scaleMatrix, barWidth, barHeight);

    // No rotation needed for the slider, so the rotation matrix is set to identity
    AEMtx33 rotationMatrix;
    AEMtx33Identity(&rotationMatrix);

    // center the x and y to 0,0
    AEMtx33 translateMatrix;
    AEMtx33Trans(&translateMatrix, x - (AEGfxGetWindowWidth() / static_cast<float>(2)) + (barWidth / static_cast<float>(2)), y - (AEGfxGetWindowHeight() / static_cast<float>(2)) + (barHeight / static_cast<float>(2)));

    // Concatenate the matrices: translate * rotate * scale
    AEMtx33Concat(&transform, &rotationMatrix, &scaleMatrix);
    AEMtx33Concat(&transform, &translateMatrix, &transform);

    AEGfxSetRenderMode(AE_GFX_RM_COLOR);
    // Set the color for the bar
    AEGfxSetColorToMultiply(r, g, b, 1.0f); // RGB color with full alpha

    // Apply the transformation
    AEGfxSetTransform(transform.m);

    // Draw the rectangle
    AEGfxMeshDraw(pMesh, AE_GFX_MDM_TRIANGLES);

    AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f); // RGB color with full alpha
}

void UISlider::CalculatePercentageFilled(float currentValue, float maxValue) 
{
    if (maxValue == 0) 
    {
        percentageFilled = 0;
    }
    else {
        percentageFilled = currentValue / maxValue;
    }
}
