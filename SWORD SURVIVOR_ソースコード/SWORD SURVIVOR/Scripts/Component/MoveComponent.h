#pragma once
#include "Component.h"
#include "DxLib.h"
#include "../CoreType/Transform.h"

class MoveComponent : public Component
{
public:
	MoveComponent(Transform& _transform);

	void Update(const float _gameSpeed) override;

	//回転を指定する関数
	void SetRotate(const float _rotateSpeed, const float _radian, const VECTOR _axis) 
	{ 
		rotateSpeed = _rotateSpeed;
		targetRadian = _radian;
		axis = _axis;
	}
	//回転を止める関数
	void StopRotate() { rotateSpeed = 0.0f; }

	//移動を指定
	void SetMove(const VECTOR _moveSpeed) { moveSpeed = _moveSpeed; }
	//移動を止める関数
	void StopMove() { moveSpeed = VGet(0.0f, 0.0f, 0.0f); }

private:
	//回転速度
	float rotateSpeed = 0.0f;
	//目標角度
	float targetRadian = 0.0f;
	//回転する軸ベクトル
	VECTOR axis = VGet(0.0f, 0.0f, 0.0f);

	//移動速度
	VECTOR moveSpeed = VGet(0.0f, 0.0f, 0.0f);
	//ワールドの前方ベクトル
	VECTOR worldForwardVec = VGet(1.0f, 0.0f, 0.0f);
	//ワールドの右方ベクトル
	VECTOR worldRightVec = VGet(0.0f, 0.0f, 1.0f);

	//オーナーのトランスフォームの参照
	Transform& transform;
};