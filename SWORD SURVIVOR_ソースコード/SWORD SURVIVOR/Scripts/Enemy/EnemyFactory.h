#pragma once
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include "Enemy.h"
#include<memory>

enum class EnemyType
{
	Golem,
	Mutant,
};

class EnemyFactory
{
public:
	EnemyFactory(Game& _game, GameContext& _Context);

	//敵を作成する関数
	std::unique_ptr<Enemy> Create(const EnemyType _type);

private:
	//ゲームの参照
	Game& game;
	//コンテキストの参照
	GameContext& context;
};