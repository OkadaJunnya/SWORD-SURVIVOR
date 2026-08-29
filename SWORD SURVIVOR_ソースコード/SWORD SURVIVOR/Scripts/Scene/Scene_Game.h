#pragma once
#include "Scene.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include "../Enemy/EnemyFactory.h"
#include "../Manager/EnemyManager.h"
#include "../Manager/WaveManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/StageManager.h"
#include "../Player/PlayerStatus.h"
#include "../Input/InputMap.h"
#include "../UI/UI_Canvas.h"
#include <memory>

class Scene_Game : public Scene
{
public:
	Scene_Game(Game& _game, GameContext& _context, SceneManager& _sceneManager);

	void Update(const float _gameSpeed) override;

private:
	//プレイヤーステータス
	PlayerStatus playerStatus;
	//プレイヤーインプットマップ
	std::unique_ptr<InputMap> playerInputMap = nullptr;
	//ステージマネージャー
	std::unique_ptr<StageManager> stageManager = nullptr;

	//ゲームの参照
	Game& game;
	//コンテキストの参照
	GameContext& context;
	//ポーズUIキャンバスのポインタ
	UI_Canvas* pauseCanvasPtr = nullptr;
};