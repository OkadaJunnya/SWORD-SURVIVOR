#pragma once
#include "SceneManager.h"
#include "../Stage/Stage.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include "../Player/PlayerStatus.h"
#include "../Input/InputMap.h"
#include <memory>
#include <vector>

enum class StageType
{
	NormalEnemy,
	BossEnemy,
	AllStageClear,
	StageFailed,
};

struct StageData
{
	//ステージタイプ群
	std::vector<StageType> types;
};

class StageManager
{
public:
	StageManager(Game& _game, GameContext& _context, SceneManager& _sceneManager, const StageData& _data,
		PlayerStatus& _playerStatus, InputMap& _playerInputMap);

	//更新処理
	void Update(const float _gameSpeed);

	//ステージ変更をリクエストする関数
	void RequestChangeStage(const StageType _type);

private:
	//ステージカウント
	int stageCount = 0;

	//次のステージに進むサークルを生成したかを判定する変数
	bool isCircleSpawned = false;
	//次のステージを所有しているかを判定する変数
	bool hasNextStage = false;
	//ステージをすべてクリアしたかを判定する変数
	bool isAllStageClear = false;

	//次のステージタイプ
	StageType nextStage = StageType::NormalEnemy;
	//ステージデータ
	StageData data;
	//現在のステージクラス
	std::unique_ptr<Stage> currentStage = nullptr;

	//ゲームの参照
	Game& game;
	//コンテキストの参照
	GameContext& context;
	//シーンマネージャーの参照
	SceneManager& sceneManager;

	//プレイヤーステータスの参照
	PlayerStatus& playerStatus;
	//プレイヤーインプットマップの参照
	InputMap& playerInputMap;

	//次のステージを所有しているかを調べる関数
	void CheckNextStage();
	//ステージ変更を行う関数
	void ChangeStage();
};