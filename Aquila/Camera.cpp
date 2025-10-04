#include "Camera.h"

Camera::Camera() : posX(0.0f), posY(0.0f), angle(0.0f), rotationSpeed(0.035f), zoomlevel(1.f), smoothTime(0.3f) // Initialize rotationSpeed here, adjust as needed
{
    // Constructor initializes the camera position, rotation, and rotation speed
}

Camera& Camera::GetInstance()
{
    static Camera instance;
    return instance;
}


// Added damping to set position
void Camera::SetPosition(float x, float y)
{
    //posX = x;
    //posY = y;

    float dt = static_cast<f32>(AEFrameRateControllerGetFrameTime());
    float velX = (x - posX) / smoothTime;
    float velY = (y - posY) / smoothTime;
    float dampX = -2.0f * sqrtf(smoothTime) * (posX - x) - velX;
    float dampY = -2.0f * sqrtf(smoothTime) * (posY - y) - velY;
    velX += dampX * dt;
    velY += dampY * dt;

    // Update the position
    if (fabsf(x - posX) < EPSILON) {
        posX = x;
    }
    else {
        posX += velX * dt;
    }

    if (fabsf(y - posY) < EPSILON) {
        posY = y;
    }
    else {
        posY += velY * dt;
    }
}

void Camera::GetPosition(float& x, float& y) const
{
    x = posX;
    y = posY;
}

void Camera::SetRotation(float newAngle)
{
    this->angle = newAngle;
}

float Camera::GetRotation() const
{
    return angle;
}

void Camera::Update()
{
    if (AEInputCheckCurr(AEVK_Q) || AEInputCheckCurr(AEVK_O))
    {
        angle += rotationSpeed;
    }
    if (AEInputCheckCurr(AEVK_E) || AEInputCheckCurr(AEVK_P))
    {
        angle -= rotationSpeed;
    }

    // Zoom in and out using the number pad + and - keys. Planning to add interpolation for smoother zooming
 //   if (AEInputCheckCurr(AEVK_NUM_PLUS) || AEInputCheckCurr(AEVK_9))
 //   {
	//	zoomlevel = GetZoom() * 1.05f; // Increment zoom level by zoom speed
	//}
 //   if (AEInputCheckCurr(AEVK_NUM_MINUS) || AEInputCheckCurr(AEVK_0))
 //   {
 //       zoomlevel = GetZoom() > 0.25f ? GetZoom() * 0.95f : GetZoom(); // Decrement zoom level by zoom spee
 //   }

}


float Camera::GetZoom() const
{
	return zoomlevel;
}


void Camera::SetZoom(float zoom)
{
    this->zoomlevel = zoom;
}