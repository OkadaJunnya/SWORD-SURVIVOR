#pragma once
#include "Component.h"
#include "DxLib.h"
#include "../CoreType/Transform.h"

class RigidbodyComponent : public Component
{
public:
	RigidbodyComponent(Transform& _transform, const bool _useGravity = true);

	void Update(const float _gameSpeed) override;

	//速度を取得する関数
	VECTOR GetVelocity() const { return velocity; }
	//速度を指定する関数
	void SetVelocity(const VECTOR _velocity) { velocity = _velocity; }
	//速度に値を加える関数
	void AddVelocity(const VECTOR _add) { velocity = VAdd(velocity, _add); }

private:
	//重力
	float gravity = -9.8f / 3;
	//オブジェクトにかかる速度
	VECTOR velocity = VGet(0.0f, 0.0f, 0.0f);
	//重力計算を行うか判定するフラグ
	bool useGravity = true;

	//オーナートランスフォームの参照
	Transform& transform;
};