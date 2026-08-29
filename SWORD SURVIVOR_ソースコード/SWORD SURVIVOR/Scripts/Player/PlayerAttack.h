#pragma once
#include "Player.h"
#include "../CoreType/GameObject.h"
#include "../Component/OBBComponent.h"
#include "../GameMain/GameContext.h"
#include "../Component/HPComponent.h"

class PlayerAttack : public GameObject
{
public:
	PlayerAttack(Player& _owner, GameContext& _context, const VECTOR _center, const VECTOR _size);
	virtual ~PlayerAttack() = default;

	//ヒット可能変数を変更する関数
	virtual void SetCanHit(const bool _hit);

protected:
	//モデルの攻撃判定のフレーム
	int attackFrame = -1;

	//オーナーの参照
	Player& owner;
	//コンテキストの参照
	GameContext& context;
	//当たり判定のポインタ
	OBBComponent* obb = nullptr;

	virtual void OnTriggerEnter(OBBComponent& _other) override;
};