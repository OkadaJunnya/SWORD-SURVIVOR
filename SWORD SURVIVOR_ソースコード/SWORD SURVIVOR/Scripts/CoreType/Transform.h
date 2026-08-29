#pragma once
#include "DxLib.h"
#include "Quaternion.h"

class Transform
{
public:
	Transform(){}

	//座標を指定する関数
	void SetPosition(const VECTOR _pos) { position = _pos; }
	//座標を渡された値分増加する関数
	void AddPosition(const VECTOR _addPos) { position = VAdd(position, _addPos); }
	//座標を取得する関数
	VECTOR GetPosition() const { return position; }

	//回転を指定する関数
	void SetRotation(const Quaternion _rot) { rotation = _rot; }
	//回転を取得する関数
	Quaternion GetRotation() const { return rotation; }

	//右方ベクトルを取得する関数
	VECTOR GetRight() const
	{
		float radian = QuaternionToVector(rotation).y;
		VECTOR normVec = VNorm(VGet(-sin(radian), 0.0f, -cos(radian)));
		return normVec;
	}
	//前方ベクトルを取得する関数
	VECTOR GetForward() const
	{
		VECTOR normVec = VNorm(VCross(GetRight(), VGet(0.0f, 1.0f, 0.0f)));
		return normVec;
	}

private:
	//座標
	VECTOR position = VGet(0.0f, 0.0f, 0.0f);
	//回転
	Quaternion rotation;
};