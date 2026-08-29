#pragma once
#include "Enemy.h"
#include "EnemyAttack.h"
#include "EnemyTargetSensor.h"
#include "../Component/AnimComponent.h"
#include "../Component/MoveComponent.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include <unordered_map>
#include <functional>

class Enemy_Mutant : public Enemy
{
public:
	Enemy_Mutant(Game& _game, GameContext& _Context);
	~Enemy_Mutant();

private:
	enum class Animation
	{
		Walk,
		Attack1,
		Attack2,
		Attack3,
		JumpAttack,
		Damage,
		Dead,
	};

	//攻撃に使用する変数群
	struct Attack
	{
		//プレイヤーのアニメーション
		Animation animation;
		//攻撃判定
		EnemyAttack* attack;
		//攻撃倍率
		float attackRate = 1.0f;
		//アニメーション速度倍率
		float animPercent = 1.0f;
		//判定開始アニメーションパーセント
		float collisionStartPercent = 0.0f;
		//判定終了アニメーションパーセント
		float colliderEndPercent = 0.0f;
		//攻撃終了アニメーションパーセント
		float endPercent = 0.0f;
		//攻撃時のサウンド
		SoundID soundID;
		//サウンド再生アニメーションパーセント
		float soundPercent = 0.0f;
		//攻撃時の特別な処理を行うアニメーションパーセント
		float specialPercent = 0.0f;
		//特別な処理を持つ変数
		std::function<void()> special;

		//攻撃を開始したかを判定する変数
		bool isAttack = false;
		//攻撃の判定を発生したかを判定する変数
		bool isColliderStart = false;
		//攻撃の判定を削除したかを判定する変数
		bool isCollisionEnd = false;
		//特別処理を行ったかを判定する変数
		bool isSpecial = false;
		//サウンド再生を行ったかを判定する変数
		bool isSoundPlay = false;
	};

	//現在行う攻撃
	std::vector<Attack> attacks;
	//攻撃の番号
	int attackNum = 0;

	//追跡移動を再開する距離
	float chaseMoveReStartDistance = 300.0f;
	//追跡移動を止める距離
	float chaseMoveStopDistance = 200.0f;
	//追跡移動を行うかを判定する変数
	bool isChaseMove = true;

	//現在の時間
	float currentTime = 0.0f;
	//ひとつ前の時間
	float prevTime = 0.0f;

	//遠距離攻撃を行う距離
	float rangedAttackDis = 500.0f;
	//攻撃を行う確率
	int attackPercent = 40;
	//攻撃を開始する最小時間
	float attackStartMinTime = 3.0f;
	//攻撃を開始する最大時間
	float attackStartMaxTime = 8.0f;

	//最大HP
	int maxHP = 0;
	//HPが半分以下になっているかを判定する変数
	bool isHalfHP = false;

	//追跡中であるかを判定する変数
	bool isChase = false;

	//アニメーションハンドルリスト
	std::unordered_map<Animation, int> animHandles;

	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
	//ムーブコンポーネントのポインタ
	MoveComponent* moveComp = nullptr;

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