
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
	mat4x4 RotateX = rotateX(theta.x);

	mat4x4 RotateY = rotateY(theta.y);

	mat4x4 RotateZ = rotateZ(theta.z);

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

mat4x4 mat4::frustum(float left, float right, float bottom, float top, float near, float far)
{
	mat4x4 frustrumMatrix = {
		(2 * near) / (right - left), 0, (right + left) / (right - left), 0,
		0, (2 * near) / (top - bottom), (top + bottom) / (top - bottom), 0,
		0, 0, -1 * (far + near) / (far - near), -1 * (2 * far * near) / (far - near),
		0, 0, -1, 0
	};

	return frustrumMatrix;
}

mat4x4 mat4::perspective(float fovY, float aspect, float near, float far)
{
	mat4x4 perspectiveMatrix = {
		1 / (aspect * tan(fovY / 2)), 0, 0, 0,
		0, 1 / (tan(fovY / 2)), 0, 0,
		0, 0, -1 * (far * near) / (far - near), -1 * (2 * far * near) / (far - near),
		0, 0, -1, 0
	};

	return perspectiveMatrix;
}

mat4x4 mat4::rotateX(float angleRadians)
{
	mat4x4 RotateX = {
		1, 0, 0, 0,
		0, cos(angleRadians), -1 * sin(angleRadians), 0,
		0, sin(angleRadians), cos(angleRadians), 0,
		0, 0, 0, 1
	};

	return RotateX;
}

mat4x4 mat4::rotateY(float angleRadians)
{
	mat4x4 RotateY = {
		cos(angleRadians), 0, sin(angleRadians), 0,
		0, 1, 0, 0,
		-1 * sin(angleRadians), 0, cos(angleRadians), 0,
		0, 0, 0, 1
	};

	return RotateY;
}

mat4x4 mat4::rotateZ(float angleRadians)
{
	mat4x4 RotateZ = {
		cos(angleRadians), -1 * sin(angleRadians), 0, 0,
		sin(angleRadians), cos(angleRadians), 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	};

	return RotateZ;
}
