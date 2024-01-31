
#include <cmath>

#include <common/maths.hpp>

mat4x4 mat4::Translate(float3 translate)
{
	mat4x4 Translate = {
		1, 0, 0, translate.x,
		0, 1, 0, translate.y,
		0, 0, 1, translate.z,
		0, 0, 0, 1
	};

	return Translate;
}

mat4x4 mat4::Rotate(float3 theta)
{
	mat4x4 RotateX = {
		1, 0, 0, 0,
		0, cos(theta.x), -1 * sin(theta.x), 0,
		0, sin(theta.x), cos(theta.x), 0,
		0, 0, 0, 1
	};

	mat4x4 RotateY = {
		cos(theta.y), 0, sin(theta.y), 0,
		0, 1, 0, 0,
		-1 * sin(theta.y), 0, cos(theta.y), 0,
		0, 0, 0, 1
	};

	mat4x4 RotateZ = {
		cos(theta.z), -1 * sin(theta.z), 0, 0,
		sin(theta.z), cos(theta.z), 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	};

	mat4x4 Rotate = RotateX * RotateY * RotateZ;

	return Rotate;
}

mat4x4 mat4::Scale(float3 scale)
{
	mat4x4 Scale = {
		scale.x, 0, 0, 0,
		0, scale.y, 0, 0,
		0, 0, scale.z, 0,
		0, 0, 0, 1
	};

	return Scale;
}

mat4x4 mat4::TRS(float3 translate3f, float3 theta3f, float3 scale3f)
{
	mat4x4 translate = Translate(translate3f);

	mat4x4 rotate = Rotate(theta3f);

	mat4x4 scale = Scale(scale3f);

	mat4x4 TRS = translate * rotate * scale;
	
	return TRS;
}

mat4x4 mat4::Transposed(mat4x4 matrix)
{
	mat4x4 result = matrix;

	result.e[1] = matrix.e[4];
	result.e[2] = matrix.e[8];
	result.e[3] = matrix.e[12];
	result.e[4] = matrix.e[1];
	result.e[6] = matrix.e[9];
	result.e[7] = matrix.e[13];
	result.e[8] = matrix.e[2];
	result.e[9] = matrix.e[6];
	result.e[11] = matrix.e[14];
	result.e[12] = matrix.e[3];
	result.e[13] = matrix.e[7];
	result.e[14] = matrix.e[11];

	return result;
}

mat4x4 mat4::InvertTranslate(float3 translate)
{
	mat4x4 Translation = {
		1, 0, 0, -translate.x,
		0, 1, 0, -translate.y,
		0, 0, 1, -translate.z,
		0, 0, 0, 1
	};
	return Translation;
}