#pragma once
#include "DxLib.h"
#include <math.h>
#include <cmath>

struct Quaternion
{
	float x;
	float y;
	float z;
	float w;

	inline Quaternion(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 1.0f)
		:x{ x }, y{ y }, z{ z }, w{ w }{}

	inline Quaternion operator-() const
	{
		return Quaternion{ -x,-y,-z,-w };
	}

	inline Quaternion operator*=(const Quaternion& _right)
	{
		Quaternion q{ x,y,z,w };

		float f1, f2, f3, f4;

		//xの計算
		f1 = q.w * _right.x;
		f2 = q.x * _right.w;
		f3 = q.y * _right.z;
		f4 = -q.z * _right.y;
		x = f1 + f2 + f3 + f4;

		//yの計算
		f1 = q.w * _right.y;
		f2 = q.y * _right.w;
		f3 = q.z * _right.x;
		f4 = -q.x * _right.z;
		y = f1 + f2 + f3 + f4;

		//zの計算
		f1 = q.w * _right.z;
		f2 = q.z * _right.w;
		f3 = q.x * _right.y;
		f4 = -q.y * _right.x;
		z = f1 + f2 + f3 + f4;

		//wの計算
		f1 = q.w * _right.w;
		f2 = -q.x * _right.x;
		f3 = -q.y * _right.y;
		f4 = -q.z * _right.z;
		w = f1 + f2 + f3 + f4;

		return *this;
	}

	inline float magnitude() const
	{
		return std::sqrt(x * x + y * y + z * z + w * w);
	}

	inline Quaternion normalized()
	{
		float mag = magnitude();
		if (mag < 0.00001f) 
		{
			return Quaternion{ 0.0f,0.0f,0.0f,0.0f };
		}
		return Quaternion{ x / mag,y / mag,z / mag,w / mag };
	}
};

inline Quaternion operator+(const Quaternion& _left, const Quaternion& _right)
{
	Quaternion q;

	q.x = _left.x + _right.x;
	q.y = _left.y + _right.y;
	q.z = _left.z + _right.z;
	q.w = _left.w + _right.w;

	return q;
}

inline Quaternion operator*(const Quaternion& _left, const Quaternion& _right)
{
	Quaternion q;

	float f1, f2, f3, f4;

	//xの計算
	f1 = _left.w * _right.x;
	f2 = _left.x * _right.w;
	f3 = _left.y * _right.z;
	f4 = -_left.z * _right.y;
	q.x = f1 + f2 + f3 + f4;

	//yの計算
	f1 = _left.w * _right.y;
	f2 = _left.y * _right.w;
	f3 = _left.z * _right.x;
	f4 = -_left.x * _right.z;
	q.y = f1 + f2 + f3 + f4;

	//zの計算
	f1 = _left.w * _right.z;
	f2 = _left.z * _right.w;
	f3 = _left.x * _right.y;
	f4 = -_left.y * _right.x;
	q.z = f1 + f2 + f3 + f4;

	//wの計算
	f1 = _left.w * _right.w;
	f2 = -_left.x * _right.x;
	f3 = -_left.y * _right.y;
	f4 = -_left.z * _right.z;
	q.w = f1 + f2 + f3 + f4;

	return q;
}

//クォータニオンの回転(角度(ラジアン),回転軸)
inline Quaternion SetQuaternionRotate(const float _radian, VECTOR _axis)
{
	Quaternion q;
	float norm;
	float fcos;
	float fsin;

	q.x = q.y = q.z = q.w = 0.0f;

	norm = _axis.x * _axis.x + _axis.y * _axis.y + _axis.z * _axis.z;
	if (norm <= 0.0f)return q;

	norm = 1.0f / sqrt(norm);
	_axis.x *= norm;
	_axis.y *= norm;
	_axis.z *= norm;

	fcos = cosf(0.5f * _radian);
	fsin = sinf(0.5f * _radian);

	q.x = fsin * _axis.x;
	q.y = fsin * _axis.y;
	q.z = fsin * _axis.z;
	q.w = fcos;

	return q;
}

//クォータニオンをベクターに変換する
inline VECTOR QuaternionToVector(const Quaternion& _q)
{
	float x2 = _q.x * _q.x;
	float y2 = _q.y * _q.y;
	float z2 = _q.z * _q.z;

	float xy = _q.x * _q.y;
	float xz = _q.x * _q.z;
	float yz = _q.y * _q.z;
	float wx = _q.w * _q.x;
	float wy = _q.w * _q.y;
	float wz = _q.w * _q.z;

	float m00 = 1.0f - (2.0f * y2) - (2.0f * z2);

	float m01 = (2.0f * xy) + (2.0f * wz);

	float m10 = (2.0f * xy) - (2.0f * wz);

	float m11 = 1.0f - (2.0f * x2) - (2.0f * z2);

	float m20 = (2.0f * xz) + (2.0f * wy);

	float m21 = (2.0f * yz) - (2.0f * wx);

	float m22 = 1.0f - (2.0f * x2) - (2.0f * y2);

	float tx, ty, tz;

	if (abs(m21 - 1.0f) < 0.000001f)
	{
		tx = DX_PI_F / 2.0f;
		ty = 0.0f;
		tz = atan2(m10, m00);
	}
	else if (abs(m21 + 1.0f) < 0.000001f)
	{
		tx = -DX_PI_F / 2.0f;
		ty = 0;
		tz = atan2(m10, m00);
	}
	else
	{
		tx = asin(-m21);
		ty = atan2(m20, m22);
		tz = atan2(m01, m11);
	}

	return VGet(tx, ty, tz);
}

//クォータニオンを行列に変換する
inline MATRIX QuaternionToMatrix(const Quaternion& _q)
{
	MATRIX mat = MGetIdent();
	//X軸
	mat.m[0][0] = 1.0f - 2.0f * _q.y * _q.y - 2.0f * _q.z * _q.z;
	mat.m[0][1] = 2.0f * _q.x * _q.y + 2.0f * _q.w * _q.z;
	mat.m[0][2] = 2.0f * _q.x * _q.z - 2.0f * _q.w * _q.y;

	//Y軸
	mat.m[1][0] = 2.0f * _q.x * _q.y - 2.0f * _q.w * _q.z;
	mat.m[1][1] = 1.0f - 2.0f * _q.x * _q.x - 2.0f * _q.z * _q.z;
	mat.m[1][2] = 2.0f * _q.y * _q.z + 2.0f * _q.w * _q.x;

	//Z軸
	mat.m[2][0] = 2.0f * _q.x * _q.z + 2.0f * _q.w * _q.y;
	mat.m[2][1] = 2.0f * _q.y * _q.z - 2.0f * _q.w * _q.x;
	mat.m[2][2] = 1.0f - 2.0f * _q.x * _q.x - 2.0f * _q.y * _q.y;

	return mat;
}

//行列をクォータニオンに変換する
inline Quaternion MatrixToQuaternion(const MATRIX& _m)
{
    Quaternion q;
    float trace = _m.m[0][0] + _m.m[1][1] + _m.m[2][2];

    if (trace > 0.0f)
    {
        float s = sqrtf(trace + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (_m.m[2][1] - _m.m[1][2]) / s;
        q.y = (_m.m[0][2] - _m.m[2][0]) / s;
        q.z = (_m.m[1][0] - _m.m[0][1]) / s;
    }
    else if (_m.m[0][0] > _m.m[1][1] && _m.m[0][0] > _m.m[2][2])
    {
        float s = sqrtf(1.0f + _m.m[0][0] - _m.m[1][1] - _m.m[2][2]) * 2.0f;
        q.w = (_m.m[2][1] - _m.m[1][2]) / s;
        q.x = 0.25f * s;
        q.y = (_m.m[0][1] + _m.m[1][0]) / s;
        q.z = (_m.m[0][2] + _m.m[2][0]) / s;
    }
    else if (_m.m[1][1] > _m.m[2][2])
    {
        float s = sqrtf(1.0f + _m.m[1][1] - _m.m[0][0] - _m.m[2][2]) * 2.0f;
        q.w = (_m.m[0][2] - _m.m[2][0]) / s;
        q.x = (_m.m[0][1] + _m.m[1][0]) / s;
        q.y = 0.25f * s;
        q.z = (_m.m[1][2] + _m.m[2][1]) / s;
    }
    else
    {
        float s = sqrtf(1.0f + _m.m[2][2] - _m.m[0][0] - _m.m[1][1]) * 2.0f;
        q.w = (_m.m[1][0] - _m.m[0][1]) / s;
        q.x = (_m.m[0][2] + _m.m[2][0]) / s;
        q.y = (_m.m[1][2] + _m.m[2][1]) / s;
        q.z = 0.25f * s;
    }
	q.x = -q.x;
	q.y = -q.y;
	q.z = -q.z;

	return q.normalized();
}

//クォータニオンの球面線形補間(スタート値,目標値,補間値パラメータ)
inline Quaternion Slerp(const Quaternion& _q1, const Quaternion& _q2, float _t)
{
	Quaternion q;
	Quaternion q2_Dash;
	float cos_Theta = _q1.x * _q2.x + _q1.y * _q2.y + _q1.z * _q2.z + _q1.w * _q2.w;

	if (cos_Theta < 0.0f)
	{
		cos_Theta = -cos_Theta;
		q2_Dash = -_q2;
	}
	else
		q2_Dash = _q2;

	float t2 = 1.0f - _t;

	if (1.0 - cos_Theta > 0.001)
	{
		float theta = std::acos(cos_Theta);
		t2 = std::sin(theta * t2) / std::sin(theta);
		_t = std::sin(theta * _t) / std::sin(theta);
	}

	q.x = _q1.x * t2 + q2_Dash.x * _t;
	q.y = _q1.y * t2 + q2_Dash.y * _t;
	q.z = _q1.z * t2 + q2_Dash.z * _t;
	q.w = _q1.w * t2 + q2_Dash.w * _t;

	return q.normalized();
}