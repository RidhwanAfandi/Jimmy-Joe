#pragma once

#include <AEEngine.h>

class Camera 
{
public:
    // Gets the single instance of the Camera
    static Camera& GetInstance();

    // Function to set the camera position
    void SetPosition(float x, float y);

    // Function to get the camera position
    void GetPosition(float& x, float& y) const;

    // Function to set the camera rotation angle (in radians)
    void SetRotation(float newAngle);

    // Function to get the camera rotation angle (in radians)
    float GetRotation() const;

    // Updates the camera's rotation based on input
    void Update();

    // Function to get the camera zoom level
    float GetZoom() const;

    //setzoom
    void SetZoom(float zoom);

private:
    // Private constructor
    Camera();

    // Camera position variables
    float posX, posY;

    // Camera rotation variable
    float angle;

    // Rotation speed (radians per frame or second, depending on your update loop)
    float rotationSpeed;

    // Zoom level
    float zoomlevel;

    // Smooth time for camera movement
    float smoothTime;

    // Deleted copy constructor and assignment operator to ensure singleton
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;


};
