#pragma once

#include <common/types.hpp>

struct CameraInputs
{
    float deltaX;
    float deltaY;
    bool moveForward;
    bool moveBackward;
    // ... and more if needed
};

struct Camera
{
    Camera(int _width, int _height);

    int width;
    int height;
    float deltaX;
    float deltaY;
    float forward;

    void update(float deltaTime, const CameraInputs& inputs);
    mat4x4 getViewMatrix();
    mat4x4 getProjection();

    void showImGuiControls();
};