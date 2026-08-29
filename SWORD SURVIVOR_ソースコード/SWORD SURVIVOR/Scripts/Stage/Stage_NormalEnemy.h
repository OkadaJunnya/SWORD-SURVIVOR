#pragma once
#include "Stage.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include "../Enemy/EnemyFactory.h"
#include "../Manager/EnemyManager.h"
#include "../Manager/WaveManager.h"
#include "../Player/PlayerStatus.h"
#include "../Player/Player.h"
#include "../Input/InputMap.h"
#include "../Choice/ChoiceBuffGenerator.h"
#include "../Choice/ChoiceBuffUIFactory.h"
#include <memory>
#include <vector>

class Stage_NormalEnemy : public Stage
{
public:
	Stage_NormalEnemy(Game& _game, GameContext& _context, PlayerStatus& _playerStatus,
		InputMap& _playerInputMap);

	void Update(const float _gameSpeed) override;

private:
	int waveCount = 2;

	//エネミーファクトリー
	std::unique_ptr<EnemyFactory> enemyFactory = nullptr;
	//エネミーマネージャー
	std::unique_ptr<EnemyManager> enemyManager = nullptr;
	//ウェーブマネージャー
	std::unique_ptr<WaveManager> waveManager = nullptr;
	//選択バフ生成器
	std::unique_ptr<ChoiceBuffGenerator> choiceBuffGenerator = nullptr;
	//選択バフのUIファクトリー
	std::unique_ptr<ChoiceBuffUIFactory> choiceBuffUIFactory = nullptr;	

	//ゲームの参照
	Game& game;
	//コンテキストの参照
	GameContext& context;
	//プレイヤーのポインタ
	Player* playerPTr = nullptr;
	//プレイヤーステータスの参照
	PlayerStatus& playerStatus;

	//ウェーブをランダムに選ぶ関数
	void RandomSelectWave(std::vector<WaveData>& _waves);
};