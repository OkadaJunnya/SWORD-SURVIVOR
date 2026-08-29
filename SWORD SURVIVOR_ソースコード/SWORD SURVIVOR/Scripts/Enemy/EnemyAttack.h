#pragma once
#include "../CoreType/GameObject.h"
#include "../Manager/CollisionManager.h"
#include "../Component/OBBComponent.h"
#include "DxLib.h"
#include <string>

class Enemy;

class EnemyAttack : public GameObject
{
public:
	EnemyAttack(Enemy& _owner, CollisionManager& _collisionManager, const VECTOR _center, const VECTOR _size,
		const std::string& _frameName);

	//判定を行うかを指定する関数
	void SetCanHit(const bool _canHit);

private:
	//モデルの攻撃判定のフレーム
	int attackFrame = -1;

	//ヒットを行うかを判定する変数
	bool canHit = false;

	//オーナーの参照
	Enemy& owner;

	//判定のポインタ
	OBBComponent* obb = nullptr;

	void UpdateObject(const float _gameSpeed) override;
};