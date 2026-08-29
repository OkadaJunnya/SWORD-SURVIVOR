#pragma once
#include "Component.h"
#include "../CoreType/Transform.h"

class RendererComponent : public Component
{
public:
	RendererComponent(const int _modelHandle, Transform& _transform);

	void Draw() override;

private:
	//オーナーのモデルハンドル
	int modelHandle = -1;

	//オーナーのトランスフォームの参照
	Transform& transform;
};