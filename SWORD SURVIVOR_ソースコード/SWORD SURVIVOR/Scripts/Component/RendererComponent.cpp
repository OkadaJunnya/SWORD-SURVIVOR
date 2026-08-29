#include "RendererComponent.h"

RendererComponent::RendererComponent(const int _modelHandle, Transform& _transform)
	:transform(_transform)
{
	priority = 10;

	modelHandle = _modelHandle;
}

void RendererComponent::Draw()
{
	//クォータニオンを行列に変換
	MATRIX mat = QuaternionToMatrix(transform.GetRotation());

	//モデルをオーナーの座標に指定
	MV1SetPosition(modelHandle, transform.GetPosition());

	//行列でモデルの回転を指定
	MV1SetRotationMatrix(modelHandle, mat);

	//モデルの描画
	MV1DrawModel(modelHandle);
}
