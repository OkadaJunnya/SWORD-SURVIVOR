#pragma once
#include "PlayerState.h"
#include "../Component/AnimComponent.h"

class PlayerState_Damaged : public PlayerState
{
public:
	PlayerState_Damaged(Player* _owner, GameContext& _context, const std::string& _command);

	void UpdateState(const float _gameSpeed) override;

private:
	//被弾処理を終了するアニメーションパーセント変数
	float damagedEndPercent = 0.9f;

	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
};