#pragma once
#include "PlayerState.h"
#include "../Component/AnimComponent.h"

class PlayerState_Dead : public PlayerState
{
public:
	PlayerState_Dead(Player* _owner, GameContext& _context, const std::string& _command);

	void UpdateState(const float _gameSpeed) override;

private:
	//削除を行うパーセント
	float destroyPercent = 0.99f;

	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
};