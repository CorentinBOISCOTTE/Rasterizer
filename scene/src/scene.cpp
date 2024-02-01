
#include <imgui.h>

#include <common/maths.hpp>

#include "scene_impl.hpp"

scnImpl* scnCreate()
{
    return new scnImpl();
}

void scnDestroy(scnImpl* scene)
{
    delete scene;
}

void scnUpdate(scnImpl* scene, float deltaTime, rdrImpl* renderer)
{
    scene->update(deltaTime, renderer);
}

void scnSetImGuiContext(scnImpl* scene, struct ImGuiContext* context)
{
    ImGui::SetCurrentContext(context);
}

void scnShowImGuiControls(scnImpl* scene)
{
    scene->showImGuiControls();
}

scnImpl::scnImpl()
{
    // HERE: Load the scene
    // Setup some vertices to test
    vertices = {
        //       pos                  normal                  color              uv
        {-0.5f,-0.5f, 0.0f,      0.0f, 0.0f, 0.0f,      1.0f, 0.0f, 0.0f,     0.0f, 0.0f },
        { 0.5f,-0.5f, 0.0f,      0.0f, 0.0f, 0.0f,      0.0f, 1.0f, 0.0f,     0.0f, 0.0f },
        { 0.0f, 0.5f, 0.0f,      0.0f, 0.0f, 0.0f,      0.0f, 0.0f, 1.0f,     0.0f, 0.0f },
    };
}

scnImpl::~scnImpl()
{
    // HERE: Unload the scene
}

void scnImpl::update(float deltaTime, rdrImpl* renderer)
{
    // HERE: Update (if needed) and display the scene

    // Hard coded matrix
    // TODO: Remove this and use proper functions !
    mat4x4 matrix = mat4::TRS({ 0.f, 0.f, 2.f }, { 0.f, (float)time * 2.f, 0.f }, { 1.f, 1.f, 1.f });
    mat4x4 matrix2 = mat4::TRS({ 3.f, 0.f, 7.f }, { 0.f, (float)time * 2.f, 0.f }, { 1.f, 1.f, 1.f });


    //matrix = matrix * mat4::rotateY((float)(time * 2.0));

    rdrSetModel(renderer, matrix);

    // Draw
    rdrDrawTriangles(renderer, vertices.data(), (int)vertices.size());
    rdrSetModel(renderer, matrix2);
    rdrDrawTriangles(renderer, vertices.data(), (int)vertices.size());

    time += deltaTime;
}

void scnImpl::showImGuiControls()
{
    ImGui::SliderFloat("scale", &scale, 0.f, 10.f);
}
