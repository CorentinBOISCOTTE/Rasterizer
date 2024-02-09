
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

    mat4x4 matrix = mat4::TRS(translation, rotation, scaling);
    mat4x4 matrix2 = mat4::TRS({ 3.f + translation.x, translation.y, 7.f + translation.z }, { rotation.x, (float)time * 2.f + rotation.y, rotation.z }, scaling);
    mat4x4 matrix3 = mat4::TRS({ 3.f - translation.x, translation.y, 4.f + translation.z }, rotation, scaling);

    //matrix = matrix * mat4::rotateY((float)(time * 2.0));


    // Draw
    rdrSetModel(renderer, matrix);
    rdrDrawTriangles(renderer, vertices.data(), (int)vertices.size());
    rdrSetModel(renderer, matrix2);
    rdrDrawTriangles(renderer, vertices.data(), (int)vertices.size());
    rdrSetModel(renderer, matrix3);
    rdrDrawTrianglesLines(renderer, vertices.data(), (int)vertices.size());

    time += deltaTime;
}

void scnImpl::showImGuiControls()
{
    ImGui::PushItemWidth(350);

    if (ImGui::Button("Reset"))
    {
        translation = { 0.f, 0.f, 2.f };
        rotation = { 0.f, 0.f, 0.f };
        scaling = { 0.5f, 0.5f, 0.5f };
    };

    ImGui::SameLine();
    ImGui::Checkbox("Link", &proportional);
    if (proportional == true)
    {
        ImGui::SliderFloat("X-Y Translation", &_translation, 0.f, 20.f);
        ImGui::SameLine();
        ImGui::SliderFloat("Z Translation ", &translation.z, 0.f, 20.f);

        ImGui::SliderFloat("Rotation", &_rotation, 0.f, 10.f);

        ImGui::SliderFloat("X-YScaling", &_scaling, 0.f, 10.f);
        ImGui::SameLine();
        ImGui::SliderFloat("Z Scaling ", &scaling.z, 0.f, 10.f);

        translation.x = _translation;
        translation.y = _translation;

        rotation = { _rotation, _rotation, _rotation };

        scaling.x = _scaling;
        scaling.y = _scaling;
    }
    else
    {
        ImGui::SliderFloat3("Translation", translation.e, 0.f, 20.f);
        ImGui::SliderFloat3("Rotation", rotation.e, 0.f, 10.f);
        ImGui::SliderFloat3("Scaling", scaling.e, 0.1f, 10.f);
    }
}
