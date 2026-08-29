#include "Stage_BossEnemy.h"
#include "StageObject.h"
#include "../Camera/Camera.h"

Stage_BossEnemy::Stage_BossEnemy(Game& _game, GameContext& _context, PlayerStatus& _playerStatus,
	InputMap& _playerInputMap)
{
	enemyFactory = std::make_unique<EnemyFactory>(_game, _context);

	//プレイヤー
	auto player = std::make_unique<Player>(_game, _context, _playerStatus, _playerInputMap);

	//スタート位置を調整
	player->SetPosition(VGet(-1000.0f, 0.0f, 0.0f));

	//カメラ
	auto camera = std::make_unique<Camera>(_context.GetInputManager()->GetState());

	//ステージオブジェクト
	auto stageObject = std::make_unique<StageObject>(*_context.GetResorceManager(), *_context.GetCollisionManager());

	//それぞれのトランスフォームを渡す
	player->SetCameraTransform(&camera->GetTransform());
	camera->SetTargetTransform(&player->GetTransform());

	playerPtr = player.get();

	//ボス敵
	auto mutant = enemyFactory->Create(EnemyType::Mutant);

	bossPtr = mutant.get();

	//ゲームにオブジェクトを追加
	_game.RequestAddObject(std::move(player));
	_game.RequestAddObject(std::move(camera));
	_game.RequestAddObject(std::move(stageObject));
	_game.RequestAddObject(std::move(mutant));

	//ボス敵ステージBGMを流す
	_context.GetSoundManager()->PlayBGM(_context.GetResorceManager()->GetSound(SoundID::BossEnemyStageBGM));
}

void Stage_BossEnemy::Update(const float _gameSpeed)
{
	//ボスが生存していないなら
	if (bossPtr == nullptr || bossPtr->GetAlive() != true)
	{
		//ステージクリア
		isStageClear = true;
	}

	//プレイヤーが存在していないなら
	if (playerPtr == nullptr || playerPtr->GetAlive() != true)
	{
		//ステージ失敗
		isStageFailed = true;
	}
}
