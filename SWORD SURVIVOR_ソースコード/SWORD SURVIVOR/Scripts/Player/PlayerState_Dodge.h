#pragma once
#include "PlayerState.h"
#include "DxLib.h"
#include "../Component/AnimComponent.h"
#include "../Component/MoveComponent.h"
#include "../Component/OBBComponent.h"

class PlayerState_Dodge : public PlayerState
{
public:
	PlayerState_Dodge(Player* _owner, GameContext& _context, const std::string& _command);

	void UpdateState(const float _gameSpeed) override;

private:
	//オーナーの前方ベクトル
	VECTOR forwardVec = VGet(0.0f, 0.0f, 0.0f);

	//回避の移動速度
	float dodgeSpeed = 5.0f;

	//移動を始めるアニメーションパーセント
	float moveStartPercent = 0.1f;

	//判定が消えるアニメーションパーセント
	float colliderErasePercent = 0.05f;
	bool isColliderErase = false;

	//判定が戻るアニメーションパーセント
	float colliderCanHitPercent = 0.85f;
	bool isColliderCanHit = false;

	//移動を止めるアニメーションパーセント
	float moveStopPercent = 0.8f;
	bool isMoveStop = false;

	//回避処理を終了するアニメーションパーセント
	float dodgeEndPercent = 0.9f;

	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
	//ムーブコンポーネントのポインタ
	MoveComponent* moveComp = nullptr;
};