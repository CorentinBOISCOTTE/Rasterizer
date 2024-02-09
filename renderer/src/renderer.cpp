
#include <cstdio>
#include <cstring>
#include <cassert>

#include <imgui.h>

#include <common/maths.hpp>

#include "renderer_impl.hpp"

rdrImpl* rdrInit(float* colorBuffer32Bits, float* depthBuffer, int width, int height)
{
    rdrImpl* renderer = new rdrImpl();

    renderer->fb.colorBuffer = reinterpret_cast<float4*>(colorBuffer32Bits);
    renderer->fb.depthBuffer = depthBuffer;
    renderer->fb.width  = width;
    renderer->fb.height = height;
    renderer->viewport = Viewport{ 0, 0, width, height };
    renderer->model = mat4::identity();

    return renderer;
}

void rdrShutdown(rdrImpl* renderer)
{
    delete renderer;
}

void rdrSetProjection(rdrImpl* renderer, mat4x4 projectionMatrix)
{
    renderer->projection = projectionMatrix;
}

void rdrSetView(rdrImpl* renderer, mat4x4 viewMatrix)
{
    renderer->view = viewMatrix;
}

void rdrSetModel(rdrImpl* renderer, mat4x4 modelMatrix)
{
    renderer->model = modelMatrix;
}

void rdrSetViewport(rdrImpl* renderer, int x, int y, int width, int height)
{
    renderer->viewport.x = x;
    renderer->viewport.y = y;
    renderer->viewport.width = width;
    renderer->viewport.height = height;
}

void rdrSetTexture(rdrImpl* renderer, float* colors32Bits, int width, int height)
{
    // TODO
}

void drawPixel(float4* colorBuffer, int width, int height, int x, int y, float4 color)
{
    int pixelIndex = y * width + x;
    if (pixelIndex < width * height && pixelIndex > 0 && x > 0 && y > 0 && x < width && y < height)
    colorBuffer[pixelIndex] = color;
}

void drawLine(float4* colorBuffer, int width, int height, int x0, int y0, int x1, int y1, float4 color)
{
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2, e2;


    for (;;) {
        drawPixel(colorBuffer, width, height, x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void drawLine(const Framebuffer& fb, float3 p0, float3 p1, float4 color)
{
    drawLine(fb.colorBuffer, fb.width, fb.height, (int)roundf(p0.x), (int)roundf(p0.y), (int)roundf(p1.x), (int)roundf(p1.y), color);
}

float3 ndcToScreenCoords(float3 ndc, const Viewport& viewport)
{
    ndc.x = (ndc.x + 1) * viewport.width * 0.5f + viewport.x;
    ndc.y = (1 + ndc.y) * viewport.height * 0.5f + viewport.y;

    return ndc;
}

void drawTriangleLines(rdrImpl* renderer, rdrVertex* vertices)
{
    // Store triangle vertices positions
    float4 localCoords[3] = {
        { vertices[0].x, vertices[0].y, vertices[0].z, 1 },
        { vertices[1].x, vertices[1].y, vertices[1].z, 1 },
        { vertices[2].x, vertices[2].y, vertices[2].z, 1 },
    };

    mat4x4 MVP = renderer->projection * renderer->view * renderer->model;
    
    // Local space (v3) -> Clip space (v4)
    float4 clipCoords[3] = {
        MVP * localCoords[0],
        MVP * localCoords[1],
        MVP * localCoords[2],
    };
    
    if (clipCoords[0].xyz >= -clipCoords[0].w || clipCoords[0].xyz <= clipCoords[0].w && clipCoords[0].w <= 0)
        if (clipCoords[1].xyz >= -clipCoords[1].w || clipCoords[1].xyz <= clipCoords[1].w && clipCoords[1].w <= 0)
            if (clipCoords[2].xyz >= -clipCoords[2].w || clipCoords[2].xyz <= clipCoords[2].w && clipCoords[0].w <= 0)
                return;

    // Clip space (v4) to NDC (v3)
    float3 ndcCoords[3] = {
        { clipCoords[0].xyz / clipCoords[0].w },
        { clipCoords[1].xyz / clipCoords[1].w },
        { clipCoords[2].xyz / clipCoords[2].w },
    };

    // NDC (v3) to screen coords (v2)
    float3 screenCoords[3] = {
        { ndcToScreenCoords(ndcCoords[0], renderer->viewport) },
        { ndcToScreenCoords(ndcCoords[1], renderer->viewport) },
        { ndcToScreenCoords(ndcCoords[2], renderer->viewport) },
    };

    // Draw triangle wireframe
    drawLine(renderer->fb, screenCoords[0], screenCoords[1], renderer->lineColor);
    drawLine(renderer->fb, screenCoords[1], screenCoords[2], renderer->lineColor);
    drawLine(renderer->fb, screenCoords[2], screenCoords[0], renderer->lineColor);
}

void drawTriangle(rdrImpl* renderer, rdrVertex* vertices)
{
    // Store triangle vertices positions
    float4 localCoords[3] = {
        { vertices[0].x, vertices[0].y, vertices[0].z, 1 },
        { vertices[1].x, vertices[1].y, vertices[1].z, 1 },
        { vertices[2].x, vertices[2].y, vertices[2].z, 1 },
    };

    mat4x4 MVP = renderer->projection * renderer->view * renderer->model;

    // Local space (v3) -> Clip space (v4)
    float4 clipCoords[3] = {
        MVP * localCoords[0],
        MVP * localCoords[1],
        MVP * localCoords[2],
    };

    if (clipCoords[0].xyz >= -clipCoords[0].w || clipCoords[0].xyz <= clipCoords[0].w && clipCoords[0].w <= 0)
        if (clipCoords[1].xyz >= -clipCoords[1].w || clipCoords[1].xyz <= clipCoords[1].w && clipCoords[1].w <= 0)
            if (clipCoords[2].xyz >= -clipCoords[2].w || clipCoords[2].xyz <= clipCoords[2].w && clipCoords[0].w <= 0)
                return;

    // Clip space (v4) to NDC (v3)
    float3 ndcCoords[3] = {
        { clipCoords[0].xyz / clipCoords[0].w },
        { clipCoords[1].xyz / clipCoords[1].w },
        { clipCoords[2].xyz / clipCoords[2].w },
    };

    // NDC (v3) to screen coords (v2)
    float3 screenCoords[3] = {
        { ndcToScreenCoords(ndcCoords[0], renderer->viewport) },
        { ndcToScreenCoords(ndcCoords[1], renderer->viewport) },
        { ndcToScreenCoords(ndcCoords[2], renderer->viewport) },
    };

    float4 color0 = { 1.f, 1.f, 0.f, 1.f };
    float4 color1 = { 0.f, 1.f, 1.f, 1.f };
    float4 color2 = { 1.f, 0.f, 1.f, 1.f };

    float minX = maths::Min(screenCoords[0].x, maths::Min(screenCoords[1].x, screenCoords[2].x));
    if (minX < 0.f)
        minX = 0.f;
    float maxX = maths::Max(screenCoords[0].x, maths::Max(screenCoords[1].x, screenCoords[2].x));
    if (maxX > renderer->fb.width - 1)
        maxX = renderer->fb.width - 1;
    float minY = maths::Min(screenCoords[0].y, maths::Min(screenCoords[1].y, screenCoords[2].y));
    if (minY < 0.f)
        minY = 0.f;
    float maxY = maths::Max(screenCoords[0].y, maths::Max(screenCoords[1].y, screenCoords[2].y));
    if (maxY > renderer->fb.height - 1)
        maxY = renderer->fb.height - 1;

    float triangleArea = maths::TriangleArea(screenCoords[0], screenCoords[1], screenCoords[2]);

    for (int x = minX; x <= maxX; x++)
    {
        for (int y = minY; y <= maxY; y++)
        {
            float area1 = { maths::TriangleArea({(float)x, (float)y, 0.f}, screenCoords[1], screenCoords[2]) };
            float area2 = { maths::TriangleArea({(float)x, (float)y, 0.f}, screenCoords[2], screenCoords[0]) };
            float area3 = { maths::TriangleArea({(float)x, (float)y, 0.f}, screenCoords[0], screenCoords[1]) };

            float w1 = area1 / triangleArea;
            float w2 = area2 / triangleArea;
            float w3 = area3 / triangleArea;

            if (w1 >= 0.f && w2 >= 0.f && w3 >= 0.f)
            {
                float z = ((screenCoords[0].z * w1) + (screenCoords[1].z * w2) + (screenCoords[2].z * w3));
                if (z >= renderer->fb.depthBuffer[renderer->fb.width * y + x])
                {
                    renderer->fb.depthBuffer[renderer->fb.width * y + x] = z;
                    drawPixel(renderer->fb.colorBuffer, renderer->fb.width, renderer->fb.height, x, y, (color0 * w1) + (color1 * w2) + (color2 * w3));
                }
            }
        }
    }
}

void rdrDrawTriangles(rdrImpl* renderer, rdrVertex* vertices, int count)
{
    // Transform vertex list to triangles into colorBuffer
    for (int i = 0; i < count; i += 3)
    {
        drawTriangle(renderer, &vertices[i]);
    }
}

void rdrDrawTrianglesLines(rdrImpl* renderer, rdrVertex* vertices, int count)
{
    // Transform vertex list to triangles into colorBuffer
    for (int i = 0; i < count; i += 3)
    {
        drawTriangleLines(renderer, &vertices[i]);
    }
}

void rdrSetImGuiContext(rdrImpl* renderer, struct ImGuiContext* context)
{
    ImGui::SetCurrentContext(context);
}

void rdrShowImGuiControls(rdrImpl* renderer)
{
    ImGui::ColorEdit4("lineColor", renderer->lineColor.e);
}
