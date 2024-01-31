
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
    mat4x4 rotationInverse = mat4::Transposed(mat4::Rotate({ 0.f, 0.f, 0.f }));
    mat4x4 translationInverse = mat4::InvertTranslate({ 0.f, 0.f, 0.f });

    mat4x4 viewMatrix = rotationInverse * translationInverse;

    return viewMatrix;
}

mat4x4 Camera::getProjection()
{
    return mat4::identity();
}

void Camera::showImGuiControls()
{
}