#pragma once
#include "Enemy.h"
#include "EnemyAttack.h"
#include "EnemyTargetSensor.h"
#include "../Component/AnimComponent.h"
#include "../Component/MoveComponent.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include <memory>

class Enemy_Golem : public Enemy
{
public:
	Enemy_Golem(Game& _game, GameContext& _Context);
	~Enemy_Golem();

private:
	//現在の待機時間
	float currentIdleTime = 0.0f;
	//移動状態に変更する時間
	float changeMoveTime = 2.5f;
	//現在の移動時間
	float currentMoveTime = 0.0f;
	//待機状態に変更する時間
	float changeIdleTime = 2.0f;

	//追跡終了する距離
	float chaseEndDistance = 2500.0f;
	//追跡移動を再開する距離
	float chaseMoveReStartDistance = 250.0f;
	//追跡移動を止める距離
	float chaseMoveStopDistance = 200.0f;
	//追跡移動を行うかを判定する変数
	bool isChaseMove = true;

	//攻撃カウント
	float attackCount = 0.0f;
	//攻撃のクールタイム
	float attackRecoveryTime = 3.0f;
	//攻撃の判定を発生するアニメーションパーセント
	float attackColliderStartPercent = 0.4f;
	//攻撃の判定を発生したかを判定する変数
	bool isAttackColliderStart = false;
	//攻撃の判定を削除するアニメーションパーセント
	float attackColliderEndPercent = 0.7f;
	//攻撃の判定を削除したかを判定する変数
	bool isAttackColliderEnd = false;
	//攻撃を終了するアニメーションパーセント
	float attackEndPercent = 0.85f;
	//攻撃時のサウンド
	SoundID soundID = SoundID::GolemAttack;
	//サウンド再生アニメーションパーセント
	float soundPercent = 0.35f;
	//サウンド再生を行ったかを判定する変数
	bool isSoundPlay = false;

	//被弾状態を終了するアニメーションパーセント
	float damagedEndPercent = 0.8f;

	//追跡中であるかを判定する変数
	bool isChase = false;

	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
	//ムーブコンポーネントのポインタ
	MoveComponent* moveComp = nullptr;

	//攻撃判定オブジェクトのポインタ
	EnemyAttack* attack = nullptr;
	//ターゲットセンサーのポインタ
	EnemyTargetSensor* targetSensor = nullptr;

	//コンテキストの参照
	GameContext& context;

	void UpdateObject(const float _gameSpeed) override;

	void UpdateIdleState(const float _gameSpeed) override;
	void UpdateMoveState(const float _gameSpeed) override;
	void UpdateChaseState(const float _gameSpeed) override;
	void UpdateAttackState(const float _gameSpeed)  override;
	void UpdateDamagedState(const float _gameSpeed) override;
	void UpdateDeadState(const float _gameSpeed) override;

	void OnTriggerEnter(OBBComponent& _other) override;
};