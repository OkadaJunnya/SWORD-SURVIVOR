#pragma once
#include <string>
#include "../GameMain/GameContext.h"

class Player;

class PlayerState
{
public:
	PlayerState(Player* _owner, GameContext& _context, const std::string& _command) 
		:owner(_owner), context(_context){}
	virtual ~PlayerState() = default;

	//Stateの更新処理
	virtual void UpdateState(const float _gameSpeed) = 0;

protected:
	//オーナーのポインタ
	Player* owner;

	//コンテキストの参照
	GameContext& context;
};