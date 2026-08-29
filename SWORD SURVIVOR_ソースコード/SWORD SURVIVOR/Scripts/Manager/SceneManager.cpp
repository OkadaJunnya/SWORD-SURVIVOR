#include "SceneManager.h"
#include "../Scene/Scene_Game.h"
#include "../Scene/Scene_Title.h"
#include "../Scene/Scene_Clear.h"
#include "../Scene/Scene_GameOver.h"
#include "../Scene/Scene_Test.h"
#include "../GameMain/Game.h"

SceneManager::SceneManager(Game& _game, GameContext& _context, const SceneType _type)
	:game(_game), context(_context)
{
	nextScene = _type;

	//初期シーンに変更
	ChangeScene();
}

void SceneManager::Update(const float _gameSpeed)
{
	CheckNextScene();

	//現在のシーンの更新
	currentScene->Update(_gameSpeed);

	CheckNextScene();
}

void SceneManager::RequestChangeScene(const SceneType _type)
{
	//次のシーンを所有
	hasNextScene = true;
	//タイプを保持
	nextScene = _type;
}

void SceneManager::CheckNextScene()
{
	//次のシーンを所有しているなら
	if (hasNextScene)
	{
		//シーン変更
		ChangeScene();
		hasNextScene = false;
	}
}

void SceneManager::ChangeScene()
{
	//オブジェクト等をリセットする
	game.ClearAllObjects();
	context.GetUIManager()->ClearAllUIs();
	context.GetEffectManager()->ClearAllEffects();
	context.GetSoundManager()->StopCurrentBGM();

	//タイプに応じてシーンを切り替える
	switch (nextScene)
	{
	case SceneType::Title:
		currentScene.reset(new Scene_Title(context, *this));
		break;
	case SceneType::Game:
		currentScene.reset(new Scene_Game(game, context, *this));
		break;
	case SceneType::Clear:
		currentScene.reset(new Scene_Clear(context, *this));
		break;
	case SceneType::GameOver:
		currentScene.reset(new Scene_GameOver(context, *this));
		break;
	case SceneType::Test:
		currentScene.reset(new Scene_Test(game, context, *this));
		break;
	}
}
