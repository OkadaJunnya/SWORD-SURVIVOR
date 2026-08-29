#include "MoveComponent.h"
#include "../CoreType/Quaternion.h"
#include <math.h>

MoveComponent::MoveComponent(Transform& _transform)
	:transform(_transform)
{
}

void MoveComponent::Update(const float _gameSpeed)
{
	//回転速度が0より大きいなら
	if (rotateSpeed > 0.0f)
	{
		//回転後の値
		Quaternion endRot = SetQuaternionRotate(targetRadian, axis);

		//Slerpで回転する
		transform.SetRotation(Slerp(transform.GetRotation(), endRot, rotateSpeed * _gameSpeed));
	}

	//スピードベクトルの絶対値が0より大きいなら
	if (fabs(moveSpeed.x) > 0.0f || fabs(moveSpeed.z) > 0.0f)
	{
		//前方ベクトルに移動ベクトルを乗算する
		VECTOR forwardVec = VScale(worldForwardVec, moveSpeed.x * _gameSpeed);
		//右方ベクトルに移動ベクトルを乗算する
		VECTOR rightVec = VScale(worldRightVec, moveSpeed.z * _gameSpeed);

		//オーナートランスフォームの座標に加算する
		transform.AddPosition(VAdd(forwardVec, rightVec));
	}
}
