#pragma once
#include "../Component/OBBComponent.h"
#include "DxLib.h"

struct Ray
{
	Ray(VECTOR _origin, VECTOR _dir)
		:origin(_origin), dir(_dir){ }
	//発射位置
	VECTOR origin = VGet(0.0f, 0.0f, 0.0f);
	//方向
	VECTOR dir = VGet(0.0f, 0.0f, 0.0f);
};

struct RaycastParams
{
	RaycastParams(float _maxDistance, bool _ignoreTrigger = true)
		:maxDistance(_maxDistance), ignoreTrigger(_ignoreTrigger) {}

	//最大距離
	float maxDistance = 0.0f;
	//トリガーとの判定を行うかを持つ変数
	bool ignoreTrigger = true;
	//タグマスク
	ColliderTagMask tagMask;
	//判定を行わないcolliderのポインタ
	OBBComponent* ignoreOBB = nullptr;
};

struct RaycastHit
{
	//ヒットしたかを持つ変数
	bool hit = false;
	//ヒットした距離
	float dis = 0.0f;
	//ヒットした座標
	VECTOR position = VGet(0.0f, 0.0f, 0.0f);
	//ヒットしたcolliderのポインタ
	OBBComponent* hitOBB = nullptr;
};

bool IntersectRayOBB(Ray& _ray, OBBComponent& _obb, float& _t);

bool RaycastOBB(Ray& _ray, OBBComponent& _obb, const float _maxDistance, float& _outT);