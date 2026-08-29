#pragma once
#include "../CoreType/GameObject.h"

class Enemy : public GameObject
{
public:
	Enemy()
	{
		rendererLayer = RenderLayer::Character;
	}

	//攻撃力を取得する関数
	float GetAttackPower() const { return attackPower; }

	//HPを取得する関数
	int GetHP() const { return hp; }

protected:
	enum class State
	{
		Idle,
		Move,
		Chase,
		Attack,
		Damaged,
		Dead,
	};

	//体力
	int hp = 50;
	//攻撃力
	float attackPower = 1.0f;
	//移動速度
	float moveSpeed = 1.0f;
	//回転速度
	float rotateSpeed = 0.17f;
	//アニメーション速度
	float animSpeed = 1.0f;

	//現在の状態
	State currentState = State::Idle;

	//追跡を行うターゲットのトランスフォームのポインタ
	Transform* targetTransform = nullptr;

	//Idle状態時の更新処理
	virtual void UpdateIdleState(const float _gameSpeed) = 0;
	//Move状態時の更新処理
	virtual void UpdateMoveState(const float _gameSpeed) = 0;
	//Chase状態時の更新処理
	virtual void UpdateChaseState(const float _gameSpeed) = 0;
	//Attack状態時の更新処理
	virtual void UpdateAttackState(const float _gameSpeed) = 0;
	//Damaged状態時の更新処理
	virtual void UpdateDamagedState(const float _gameSpeed) = 0;
	//Dead状態時の更新処理
	virtual void UpdateDeadState(const float _gameSpeed) = 0;
};