#pragma once
#include "PlayerAttack.h"
#include "../Component/OBBComponent.h"
#include "../GameMain/GameContext.h"

class PlayerAttack_Sword : public PlayerAttack
{
public:
	PlayerAttack_Sword(Player& _owner, GameContext& _context, const VECTOR _center, const VECTOR _size);

private:
	void UpdateObject(const float _gameSpeed) override;
};