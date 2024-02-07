#pragma once

#include <cmath>

#include "types.hpp"
#include <stdbool.h>

// Constant and common maths functions
namespace maths
{
    const float TAU = 6.283185307179586476925f;

    inline float cos(float x) { return cosf(x); }
    inline float sin(float x) { return sinf(x); }
    inline float tan(float x) { return tanf(x); }

    inline float DotProduct2D(float3 v1, float3 v2)
    {
        return v1.x * v2.x + v1.y * v2.y;
    }

    inline float CrossProduct(float v1Norm, float v2Norm, float angle)
    {
        return v1Norm * v2Norm * sin(angle);
    }

    inline float TriangleArea(float3 v1, float3 v2)
    {
        float v1Norm = sqrtf(powf(v1.x, 2.f) + powf(v1.y, 2.f));
        float v2Norm = sqrtf(powf(v2.x, 2.f) + powf(v2.y, 2.f));
        float dotProduct = DotProduct2D(v1, v2);
        if (v1Norm * v2Norm <= 0.f)
            return 0.f;
        float angle = acosf(dotProduct / (v1Norm * v2Norm));

        float area = CrossProduct(v1Norm, v2Norm, angle) * 0.5f;

        return area;
    }

    inline float Min(float a, float b)
    {
        if (b <= a)
            return b;
        else
            return a;
    }

    inline float Max(float a, float b)
    {
        if (b >= a)
            return b;
        else
            return a;
    }
}

namespace mat4
{
    inline mat4x4 identity()
    {
        return {
            1.f, 0.f, 0.f, 0.f,
            0.f, 1.f, 0.f, 0.f,
            0.f, 0.f, 1.f, 0.f,
            0.f, 0.f, 0.f, 1.f,
        };
    }

    mat4x4 Translate(float3 translate);
    mat4x4 Rotate(float3 theta);
    mat4x4 Scale(float3 scale);
    mat4x4 TRS(float3 translate, float3 theta, float3 scale);
    mat4x4 Transposed(mat4x4 matrix);
    mat4x4 InvertTranslate(float3 translate);
    mat4x4 frustum(float left, float right, float bottom, float top, float near, float far);
    mat4x4 perspective(float fovY, float aspect, float near, float far);
    mat4x4 rotateX(float angleRadians);
    mat4x4 rotateY(float angleRadians);
    mat4x4 rotateZ(float angleRadians);
}

inline float4 operator*(const mat4x4& m, float4 v)
{
    float4 result = float4();

    result.x = m.e[0] * v.x + m.e[1] * v.y + m.e[2] * v.z + m.e[3] * v.w;
    result.y = m.e[4] * v.x + m.e[5] * v.y + m.e[6] * v.z + m.e[7] * v.w;
    result.z = m.e[8] * v.x + m.e[9] * v.y + m.e[10] * v.z + m.e[11] * v.w;
    result.w = m.e[12] * v.x + m.e[13] * v.y + m.e[14] * v.z + m.e[15] * v.w;

    return result;
}

inline mat4x4 operator*(const mat4x4& a, const mat4x4& b)
{
    mat4x4 result = mat4::identity();
    
    result.e[0] = a.e[0] * b.e[0] + a.e[1] * b.e[4] + a.e[2] * b.e[8] + a.e[3] * b.e[12];
    result.e[1] = a.e[0] * b.e[1] + a.e[1] * b.e[5] + a.e[2] * b.e[9] + a.e[3] * b.e[13];
    result.e[2] = a.e[0] * b.e[2] + a.e[1] * b.e[6] + a.e[2] * b.e[10] + a.e[3] * b.e[14];
    result.e[3] = a.e[0] * b.e[3] + a.e[1] * b.e[7] + a.e[2] * b.e[11] + a.e[3] * b.e[15];
    result.e[4] = a.e[4] * b.e[0] + a.e[5] * b.e[4] + a.e[6] * b.e[8] + a.e[7] * b.e[12];
    result.e[5] = a.e[4] * b.e[1] + a.e[5] * b.e[5] + a.e[6] * b.e[9] + a.e[7] * b.e[13];
    result.e[6] = a.e[4] * b.e[2] + a.e[5] * b.e[6] + a.e[6] * b.e[10] + a.e[7] * b.e[14];
    result.e[7] = a.e[4] * b.e[3] + a.e[5] * b.e[7] + a.e[6] * b.e[11] + a.e[7] * b.e[15];
    result.e[8] = a.e[8] * b.e[0] + a.e[9] * b.e[4] + a.e[10] * b.e[8] + a.e[11] * b.e[12];
    result.e[9] = a.e[8] * b.e[1] + a.e[9] * b.e[5] + a.e[10] * b.e[9] + a.e[11] * b.e[13];
    result.e[10] = a.e[8] * b.e[2] + a.e[9] * b.e[6] + a.e[10] * b.e[10] + a.e[11] * b.e[14];
    result.e[11] = a.e[8] * b.e[3] + a.e[9] * b.e[7] + a.e[10] * b.e[11] + a.e[11] * b.e[15];
    result.e[12] = a.e[12] * b.e[0] + a.e[13] * b.e[4] + a.e[14] * b.e[8] + a.e[15] * b.e[12];
    result.e[13] = a.e[12] * b.e[1] + a.e[13] * b.e[5] + a.e[14] * b.e[9] + a.e[15] * b.e[13];
    result.e[14] = a.e[12] * b.e[2] + a.e[13] * b.e[6] + a.e[14] * b.e[10] + a.e[15] * b.e[14];
    result.e[15] = a.e[12] * b.e[3] + a.e[13] * b.e[7] + a.e[14] * b.e[11] + a.e[15] * b.e[15];

    return result;
}

inline float3 operator/(float3 v, float a)
{
    v.x /= a;
    v.y /= a;
    v.z /= a;

    return v;
}

inline bool operator>=(float3 v, float a)
{
    if (v.x >= a && v.y >= a && v.z >= a)
        return true;

    return false;
}

inline bool operator<=(float3 v, float a)
{
    if (v.x <= a && v.y <= a && v.z <= a)
        return true;

    return false;
}

inline float4 operator*(float4 f1, float f2)
{
    float4 result = { f1.x * f2, f1.y * f2, f1.z * f2, f1.w };

    return result;
}

inline float4 operator+(float4 f1, float4 f2)
{
    return { f1.x + f2.x, f1.y + f2.y, f1.z + f2.z, f1.w + f2.w };
}