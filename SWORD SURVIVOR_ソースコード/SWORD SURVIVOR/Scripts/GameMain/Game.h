#pragma once
#include "DxLib.h"
#include "GameContext.h"
#include "../CoreType/GameObject.h"
#include "../CoreType/FpsControll.h"
#include "../Manager/ResorceManager.h"
#include "../Manager/CollisionManager.h"
#include "../Manager/EffectManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/InputManager.h"
#include "../Manager/UIManager.h"
#include "../Manager/SoundManager.h"
#include "../Manager/GameStateManager.h"
#include "../System/PhysicsSystem.h"
#include "../System/UIEventSystem.h"
#include <memory>
#include <vector>

//FPS値
#define FPS			60

class Game
{
public:
	Game()
	{}
	~Game();
	//初期化処理
	bool Initialize();

	//更新処理
	void Update();

	//描画処理
	void Draw();

	//オブジェクトの追加を予約する関数
	void RequestAddObject(std::unique_ptr<GameObject> _gameObject);
	//全てのオブジェクトをクリアする関数
	void ClearAllObjects();

	//ゲームを終了するかを判定する関数
	bool CheckExit();

private:
	//FPSコントロール
	std::unique_ptr<FpsControll> fpsControll = nullptr;
	//リソースマネージャー
	std::unique_ptr<ResorceManager> resorceManager = nullptr;
	//当たり判定マネージャー
	std::unique_ptr<CollisionManager> collisionManager = nullptr;
	//エフェクトマネージャー
	std::unique_ptr<EffectManager> effectManager = nullptr;
	//入力マネージャー
	std::unique_ptr<InputManager> inputManager = nullptr;
	//UIマネージャー
	std::unique_ptr<UIManager> uiManager = nullptr;
	//サウンドマネージャー
	std::unique_ptr<SoundManager> soundManager = nullptr;
	//Stateマネージャー
	std::unique_ptr<GameStateManager> stateManager = nullptr;
	//物理システム
	std::unique_ptr<PhysicsSystem> physicsSystem = nullptr;
	//UIのイベントシステム
	std::unique_ptr<UIEventSystem> uiEventSystem = nullptr;
	//シーンマネージャー
	std::unique_ptr<SceneManager> sceneManager = nullptr;

	//コンテキスト
	std::unique_ptr<GameContext> context = nullptr;

	//オブジェクト群
	std::vector<std::unique_ptr<GameObject>> gameObjects;
	//オブジェクトのキュー
	std::vector<std::unique_ptr<GameObject>> gameObjectQueue;

	//停止するスピード
	float stopSpeed = 1.0f;

	//オブジェクトの追加を行う関数
	void ApplyAddObject();
	//オブジェクトの削除を行う関数
	void DestroyObject();

	//ポーズ中かを判定する関数
	bool CheckPause(float& _gameSpeed);
};