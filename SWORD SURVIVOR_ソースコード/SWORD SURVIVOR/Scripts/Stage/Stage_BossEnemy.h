#pragma once
#include "Stage.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include "../Enemy/Enemy.h"
#include "../Enemy/EnemyFactory.h"
#include "../Player/PlayerStatus.h"
#include "../Player/Player.h"
#include "../Input/InputMap.h"
#include <memory>
#include <vector>

class Stage_BossEnemy : public Stage
{
public:
	Stage_BossEnemy(Game& _game, GameContext& _context, PlayerStatus& _playerStatus,
		InputMap& _playerInputMap);

	void Update(const float _gameSpeed) override;

private:
	//エネミーファクトリー
	std::unique_ptr<EnemyFactory> enemyFactory = nullptr;

	//プレイヤーのポインタ
	Player* playerPtr = nullptr;
	//ボスのポインタ
	Enemy* bossPtr = nullptr;
};
