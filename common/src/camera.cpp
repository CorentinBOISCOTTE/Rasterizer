
#include <imgui.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <common/maths.hpp>

#include <common/camera.hpp>

#include <iostream>

Camera::Camera(int _width, int _height)
{
    width = _width;
    height = _height;
    deltaX = 0.f;
    deltaY = 0.f;
    forward = 0.f;
}

void Camera::update(float deltaTime, const CameraInputs& inputs)
{
    deltaX += inputs.deltaX * 0.05f * deltaTime;
    deltaY += inputs.deltaY * 0.05f * deltaTime;
    std::cout << sin(deltaX) << std::endl;

    if (inputs.moveForward == true)
    {
        forward += 1.f * deltaTime;
    }

    if (inputs.moveBackward == true)
    {
        forward -= 1.f * deltaTime;
    }
}

mat4x4 Camera::getViewMatrix()
{
    mat4x4 rotationInverse = mat4::Transposed(mat4::Rotate({ deltaY, -deltaX, 0.f }));
    mat4x4 translationInverse = mat4::InvertTranslate({ forward * sin(deltaX), 0.f, forward * fabs(cos(deltaX)) });

    mat4x4 viewMatrix = rotationInverse * translationInverse;

    return viewMatrix;
}

mat4x4 Camera::getProjection()
{
    return mat4::perspective(45.f, (float)width / (float)height, 0.1f, 100.f);
}

void Camera::showImGuiControls()
{
}
