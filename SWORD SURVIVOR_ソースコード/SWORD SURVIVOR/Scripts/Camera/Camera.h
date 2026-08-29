#pragma once
#include "../CoreType/GameObject.h"
#include "../Input/InputState.h"

class Camera : public GameObject
{
public:
	Camera(InputState& _input);

	//追尾するターゲットのトランスフォームのポインタをセットする関数
	void SetTargetTransform(Transform* _transform) { targetTransform = _transform; }

private:
	//ターゲットとカメラの距離
	VECTOR cameraToTargetDistance = VGet(0.0f, 400.0f, 400.0f);
	//カメラの注視点
	VECTOR cameraLookAtPos = VGet(0.0f, 0.0f, 0.0f);
	//カメラの回転値
	VECTOR cameraRot = VGet(0.0f, 0.0f, 0.0f);

	//カメラ速度
	float cameraSpeed = 0.2f;
	//最小ピッチ
	float minPitch = -0.7f;
	//最大ピッチ
	float maxPitch = 0.65f;

	//インプット状態の参照
	InputState& input;

	//ターゲットトランスフォームのポインタ
	Transform* targetTransform = nullptr;

	void UpdateObject(const float _gameSpeed) override;
};