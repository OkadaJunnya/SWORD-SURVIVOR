#pragma once
#include "../CoreType/GameObject.h"
#include "../Component/OBBComponent.h"
#include <vector>

class EnemyTargetSensor : public GameObject
{
public:
	EnemyTargetSensor(Transform& _ownerTransform, CollisionManager& _collisionManager, 
		const VECTOR _center, const VECTOR _size);

	//ターゲットタグを指定する関数
	void SetTargetTag(ColliderTag _tag) { targetTag = _tag; }
	//ターゲットトランスフォームのポインタを返す関数
	Transform* GetTargetTransform() const;

private:
	//オーナートランスフォームの参照
	Transform& ownerTransform;
	//ターゲットトランスフォームのポインタ
	Transform* targetTransform = nullptr;
	//ターゲットのタグ
	ColliderTag targetTag = ColliderTag::None;

	void UpdateObject(const float _gameSpeed) override;

	void OnTriggerEnter(OBBComponent& _other) override;
	void OnTriggerExit(OBBComponent& _other) override;
};