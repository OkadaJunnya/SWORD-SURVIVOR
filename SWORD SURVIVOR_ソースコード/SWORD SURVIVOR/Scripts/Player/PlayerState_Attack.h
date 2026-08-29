#pragma once
#include "PlayerState.h"
#include "PlayerAttack.h"
#include "../Manager/CollisionManager.h"
#include "../Manager/ResorceManager.h"
#include "../Component/AttackComponent.h"
#include "../Component/AnimComponent.h"
#include "../Component/MoveComponent.h"
#include <memory>
#include <vector>

class PlayerState_Attack : public PlayerState
{
public:
	PlayerState_Attack(Player* _player, GameContext& _context, const std::string& _command);
	~PlayerState_Attack();

	void UpdateState(const float _gameSpeed) override;

private:
	//攻撃に使用する変数群
	struct Attack
	{
		//プレイヤーのアニメーション
		Player::Animation animation;
		//攻撃倍率
		float attackRate = 1.0f;
		//アニメーション速度倍率
		float animPercent = 1.0f;
		//判定開始アニメーションパーセント
		float collisionStartPercent = 0.0f;
		//判定終了アニメーションパーセント
		float colliderEndPercent = 0.0f;
		//次の攻撃が可能なアニメーションパーセント
		float nextAttackCanPercent = 0.0f;
		//攻撃終了アニメーションパーセント
		float endPercent = 0.0f;
		//攻撃時のサウンド
		SoundID soundID;
		//サウンド再生アニメーションパーセント
		float soundPercent = 0.0f;

		//攻撃の判定を発生したかを判定する変数
		bool isCollisionStart = false;
		//攻撃の判定を削除したかを判定する変数
		bool isCollisionEnd = false;
		//サウンド再生を行ったかを判定する変数
		bool isSoundPlay = false;
	};

	//現在行う攻撃
	std::vector<Attack> nowAttack;
	//現在攻撃している攻撃の番号
	int attackNum = 0;
	//攻撃中に回転が可能かを判定する
	bool canAttackingRotate = false;

	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
	//ムーブコンポーネントのポインタ
	MoveComponent* moveComp = nullptr;
	//アタックコンポーネントのポインタ
	AttackComponent* attackComp = nullptr;
	//攻撃判定オブジェクトのポインタ
	PlayerAttack* currentAttack = nullptr;

	//次の攻撃が行えるかの判定する関数
	bool CheckNextAttack();
	//プレイヤーを回転する関数
	void RotateOwner();
};