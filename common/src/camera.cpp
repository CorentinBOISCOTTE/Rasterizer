
#include <imgui.h>

#include <common/maths.hpp>

#include <common/camera.hpp>

Camera::Camera(int width, int height)
{
    // width and height are useful to compute projection matrix with the right aspect ratio
}

void Camera::update(float deltaTime, const CameraInputs& inputs)
{
}

mat4x4 Camera::getViewMatrix()
{
    return mat4::identity();
}

mat4x4 Camera::getProjection()
{
    return mat4::identity();
}

void Camera::showImGuiControls()
{
}