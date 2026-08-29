#include "Game.h"
#include "../CoreType/Time.h"
#include "../Player/Player.h"
#include "../Camera/Camera.h"
#include "../Enemy/Enemy_Golem.h"
#include "../Enemy/EnemyFactory.h"
#include <algorithm>

Game::~Game()
{

}

bool Game::Initialize()
{
	//各種必要なクラスを作成
	fpsControll = std::make_unique<FpsControll>();
	resorceManager = std::make_unique<ResorceManager>();
	resorceManager->LoadAll();
	collisionManager = std::make_unique<CollisionManager>();
	effectManager = std::make_unique<EffectManager>();
	inputManager = std::make_unique<InputManager>();
	uiManager = std::make_unique<UIManager>();
	soundManager = std::make_unique<SoundManager>();
	stateManager = std::make_unique<GameStateManager>();
	physicsSystem = std::make_unique<PhysicsSystem>();
	uiEventSystem = std::make_unique<UIEventSystem>();

	context = std::make_unique<GameContext>();

	//コンテキストに追加
	context->SetCollisionManager(collisionManager.get());
	context->SetResorceManager(resorceManager.get());
	context->SetEffectManager(effectManager.get());
	context->SetInputManager(inputManager.get());
	context->SetUIManager(uiManager.get());
	context->SetSoundManager(soundManager.get());
	context->SetStateManager(stateManager.get());
	context->SetPhysicsSystem(physicsSystem.get());

	//シーンマネージャー作成&初期シーン指定
	sceneManager = std::make_unique<SceneManager>(*this, *context, SceneType::Title);
	return true;
}

void Game::Update()
{
	//ゲームの再生スピード
	float gameSpeed = fpsControll->Update() * FPS;

	//ポーズ中かを判定する変数
	const bool isPause = CheckPause(gameSpeed);

	//タイムを更新
	Time::Update(gameSpeed);

	DestroyObject();
	ApplyAddObject();

	//入力を更新
	inputManager->Update();

	//シーンを更新
	sceneManager->Update(gameSpeed);

	//ポーズ中でないなら処理を行う
	if (!isPause)
	{
		for (auto& gameObject : gameObjects)
		{
			//オブジェクトを更新
			gameObject->Update(gameSpeed);
		}

		//当たり判定を更新
		collisionManager->Update();
		//物理システムを更新(当たり判定マネージャーを渡す)
		physicsSystem->Update(*collisionManager);
	}

	//UIイベントを更新
	uiEventSystem->Update(inputManager->GetState());
	//UIを更新
	uiManager->Update(*uiEventSystem);

	DestroyObject();
	ApplyAddObject();

	//エフェクトを更新
	effectManager->Update();
}

void Game::Draw()
{
	for (auto& gameObject : gameObjects)
	{
		//オブジェクトを描画
		gameObject->Draw();
	}

	//エフェクトを描画
	effectManager->Draw();

	//UIを描画
	uiManager->Draw();
}

void Game::RequestAddObject(std::unique_ptr<GameObject> _gameObject)
{
	//オブジェクトのキューに追加
	gameObjectQueue.emplace_back(std::move(_gameObject));
}

void Game::ClearAllObjects()
{
	gameObjectQueue.clear();
	gameObjects.clear();
}

bool Game::CheckExit()
{
	//StateManagerの状態がExitなら
	if (stateManager && stateManager->GetState() == GameStateManager::State::Exit)
	{
		//trueを返す
		return true;
	}
	return false;
}

void Game::ApplyAddObject()
{
	//追加が行われたかを判定する変数
	bool isAdd = false;

	for (auto& gameObject : gameObjectQueue)
	{
		//キューのオブジェクトをオブジェクト群に追加
		gameObjects.emplace_back(std::move(gameObject));

		isAdd = true;
	}

	//追加が行われたなら
	if (isAdd)
	{
		//レイヤー順に並び変える
		std::sort(gameObjects.begin(), gameObjects.end(),
			[](const auto& a, const auto& b) 
			{
				return a->GetRendererLayer() < b->GetRendererLayer();
			});
	}

	//キューをクリア
	gameObjectQueue.clear();
}

void Game::DestroyObject()
{
	//デストロイフラグがtrueのオブジェクトを末尾に移動
	auto destroyObjects = std::remove_if(gameObjects.begin(), gameObjects.end(),
		[](std::unique_ptr<GameObject>& gameObject) { return gameObject->GetDestroy(); });

	//末尾のオブジェクトを削除
	gameObjects.erase(destroyObjects, gameObjects.end());
}

bool Game::CheckPause(float& _gameSpeed)
{
	//状態がポーズなら、またはゲームの再生スピードが一定を超えたら
	if (stateManager && stateManager->GetState() == GameStateManager::State::Pause || _gameSpeed > stopSpeed)
	{
		//再生スピードを0に
		_gameSpeed = 0.0f;
		return true;
	}
	return false;
}
