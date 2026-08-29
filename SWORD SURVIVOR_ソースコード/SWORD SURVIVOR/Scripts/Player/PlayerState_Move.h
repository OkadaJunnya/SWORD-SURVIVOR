#pragma once
#include "PlayerState.h"
#include "PlayerAttack.h"
#include "../Component/AnimComponent.h"
#include "../Component/MoveComponent.h"
#include <memory>

class PlayerState_Move : public PlayerState
{
public:
	PlayerState_Move(Player* _owner, GameContext& _context, const std::string& _command);

	void UpdateState(const float _gameSpeed) override;

private:
	//アニメーションコンポーネントのポインタ
	AnimComponent* animComp = nullptr;
	//ムーブコンポーネントのポインタ
	MoveComponent* moveComp = nullptr;
};