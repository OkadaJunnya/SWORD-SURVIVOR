#include "Camera.h"
#include "../Manager/InputManager.h"
#include "../CoreType/Ray.h"
#include <cmath>
#include <algorithm>

Camera::Camera(InputState& _input)
	:input(_input)
{
	//カメラの初期位置と回転を指定
	VECTOR normCameraToTargetDis = VNorm(cameraToTargetDistance);

	//ベクトルから角度を求める
	float radian = atan2(normCameraToTargetDis.z, -normCameraToTargetDis.x);

	//カメラの初期位置を指定
	SetRotation(SetQuaternionRotate(radian, VGet(0.0f, 1.0f, 0.0f)));

	//カメラの座標をセット
	SetCameraPositionAndTarget_UpVecY(cameraToTargetDistance, cameraLookAtPos);
}

void Camera::UpdateObject(const float _gameSpeed)
{
	if (targetTransform != nullptr)
	{
		//ターゲットの座標を注視点にする
		cameraLookAtPos = targetTransform->GetPosition();

		//マウスの移動量X
		int mouseMoveX = input.GetMousePosDeltaX();
		//マウスの移動量Y
		int mouseMoveY = input.GetMousePosDeltaY();

		//カメラスピード反映
		cameraRot.y += (mouseMoveX * DX_PI_F / 180.0f) * cameraSpeed;
		cameraRot.x -= (mouseMoveY * DX_PI_F / 180.0f) * cameraSpeed;
		
		//カメラの縦軸の回転を制限する
		if (cameraRot.x <= minPitch)
		{
			cameraRot.x = minPitch;
		}
		else if (cameraRot.x >= maxPitch)
		{
			cameraRot.x = maxPitch;
		}
		
		//回転を行列に変換
		MATRIX matX = MGetRotX(cameraRot.x);
		MATRIX matY = MGetRotY(cameraRot.y);
		MATRIX mat = MMult(matX, matY);
		
		//回転を取得
		VECTOR cameraDirection = VTransform(cameraToTargetDistance, mat);
		
		//位置を調整
		SetPosition(VAdd(cameraLookAtPos, cameraDirection));

		//カメラとターゲットの差を取得し、正規化
		VECTOR normCameraToTargetDis = VNorm(VSub(cameraLookAtPos, GetPosition()));

		//角度を取得
		float rotY = atan2(-normCameraToTargetDis.z, normCameraToTargetDis.x);

		//トランスフォームに回転を反映
		SetRotation(SetQuaternionRotate(rotY, VGet(0.0f, 1.0f, 0.0f)));
	}
	//カメラの座標をセット
	SetCameraPositionAndTarget_UpVecY(GetPosition(), cameraLookAtPos);
}