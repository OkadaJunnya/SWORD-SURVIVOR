#include "StageManager.h"
#include "../Stage/Stage_NormalEnemy.h"
#include "../Stage/Stage_BossEnemy.h"
#include "../Stage/StageChangeCircle.h"

StageManager::StageManager(Game& _game, GameContext& _context, SceneManager& _sceneManager,
	const StageData& _data, PlayerStatus& _playerStatus, InputMap& _playerInputMap)
	:game(_game), context(_context), sceneManager(_sceneManager), playerStatus(_playerStatus)
	, playerInputMap(_playerInputMap)
{
	data = _data;

	nextStage = data.types[stageCount];
	//初期ステージに変更
	ChangeStage();
}

void StageManager::Update(const float _gameSpeed)
{
	CheckNextStage();

	//すべてのステージをクリアしていないなら現在のステージを更新
	if (!isAllStageClear)
	{
		currentStage->Update(_gameSpeed);
	}

	//現在のステージクリア時
	if (currentStage->GetStageClear() && !isCircleSpawned)
	{
		//ステージを変更するワープサークル生成
		auto stageChangeCircle = std::make_unique<StageChangeCircle>(*context.GetEffectManager(),
			*context.GetResorceManager(), *context.GetCollisionManager(), *this, data.types[stageCount]);
		stageChangeCircle->SetPosition(VGet(0.0f, 0.0f, 0.0f));
		game.RequestAddObject(std::move(stageChangeCircle));
		isCircleSpawned = true;
	}

	//現在のステージ失敗時
	if (currentStage->GetStageFailed())
	{
		//ステージを変更する
		RequestChangeStage(StageType::StageFailed);
	}

	CheckNextStage();
}

void StageManager::RequestChangeStage(const StageType _type)
{
	//次のステージを所有
	hasNextStage = true;
	//タイプを保持
	nextStage = _type;
}

void StageManager::CheckNextStage()
{
	//次のステージを所有しているなら
	if (hasNextStage)
	{
		//ステージ変更
		ChangeStage();
		hasNextStage = false;
	}
}

void StageManager::ChangeStage()
{
	isCircleSpawned = false;

	//オブジェクトとエフェクトをリセット
	game.ClearAllObjects();
	context.GetEffectManager()->ClearAllEffects();

	if (stageCount < data.types.size() - 1)
	{
		stageCount++;
	}

	//タイプに応じてステージを切り替える
	switch (nextStage)
	{
	case StageType::NormalEnemy:
		currentStage = std::make_unique<Stage_NormalEnemy>(game, context, playerStatus, playerInputMap);
		break;
	case StageType::BossEnemy:
		currentStage = std::make_unique<Stage_BossEnemy>(game, context, playerStatus, playerInputMap);
		break;
	case StageType::AllStageClear:
		isAllStageClear = true;
		sceneManager.RequestChangeScene(SceneType::Clear);
		break;
	case StageType::StageFailed:
		sceneManager.RequestChangeScene(SceneType::GameOver);
		break;
	}
}
