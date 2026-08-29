#pragma once
#include "Scene.h"
#include "../GameMain/GameContext.h"
#include "../Manager/SceneManager.h"
#include "../Enemy/EnemyFactory.h"
#include "../Player/PlayerStatus.h"
#include "../Input/InputMap.h"
#include "../UI/UI_Canvas.h"
#include "../Choice/ChoiceBuffGenerator.h"
#include "../Choice/ChoiceBuffUIFactory.h"
#include <memory>

class Scene_Test : public Scene
{
public:
	Scene_Test(Game& _game, GameContext& _context, SceneManager& _sceneManager);

	void Update(const float _deltaTime) override;

private:
	//プレイヤーステータス
	PlayerStatus playerStatus;

	//プレイヤーインプットマップ
	std::unique_ptr<InputMap> playerInputMap = nullptr;
	//エネミーファクトリー
	std::unique_ptr<EnemyFactory> enemyFactory = nullptr;
	//選択バフ生成器
	std::unique_ptr<ChoiceBuffGenerator> choiceBuffGenerator = nullptr;
	//選択バフのUIファクトリー
	std::unique_ptr<ChoiceBuffUIFactory> choiceBuffUIFactory = nullptr;

	//コンテキストの参照
	GameContext& context;
	//ポーズUIキャンバスのポインタ
	UI_Canvas* pauseCanvasPtr = nullptr;
	//ボスのポインタ
	Enemy* bossPtr = nullptr;
	//プレイヤーのポインタ
	Player* playerPtr = nullptr;
};