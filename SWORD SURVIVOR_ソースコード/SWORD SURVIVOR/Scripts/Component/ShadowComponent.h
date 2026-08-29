#pragma once
#include "Component.h"
#include "DxLib.h"
#include "../CoreType/Transform.h"
#include "../CoreType/ColliderTag.h"
#include "../Component/OBBComponent.h"
#include "../System/PhysicsSystem.h"

class GameObject;

class ShadowComponent : public Component
{
public:
	ShadowComponent(PhysicsSystem& _physiciSystem, Transform& _transform, OBBComponent* _ignoreOBB,
		const int _shadowHandle, const float _size = 50.0f);

	void Update(const float _gameSpeed) override;

	void Draw() override;

	//タグマスクにタグを追加する関数
	void AddTagMask(const std::initializer_list<ColliderTag> _tags) { tagMask.Add(_tags); }

private:
	//Rayのタグマスク
	ColliderTagMask tagMask;

	//もととなるサイズ
	float size = 0.0f;
	//描画時のサイズ
	float drawSize = 0.0f;
	//Rayの最大距離
	float maxLength = 300.0f;
	//影の画像ハンドル
	int shadowHandle = -1;
	//影のAlpha値
	float shadowAlpha = 0.0f;
	//描画可能かを判定する変数
	bool canDraw = false;
	//描画座標
	VECTOR drawPos = VGet(0.0f, 0.0f, 0.0f);

	//物理システムの参照
	PhysicsSystem& physicsSystem;

	//オーナートランスフォームの参照
	Transform& transform;
	//オーナーの当たり判定のポインタ
	OBBComponent* ignoreOBB = nullptr;
};