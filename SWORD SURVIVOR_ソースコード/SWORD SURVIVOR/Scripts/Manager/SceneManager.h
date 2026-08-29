#pragma once
#include "../Scene/Scene.h"
#include "../GameMain/GameContext.h"
#include <memory>

class Game;

enum class SceneType
{
	Title,
	Game,
	Clear,
	GameOver,
	Test,
};

class SceneManager
{
public:
	SceneManager(Game& _game, GameContext& _context, const SceneType _type);

	//更新処理
	void Update(const float _gameSpeed);

	//シーン変更をリクエストする関数
	void RequestChangeScene(const SceneType _type);

private:
	//次のシーンを所有しているかを判定する変数
	bool hasNextScene = false;
	//次のシーンタイプ
	SceneType nextScene = SceneType::Title;

	//現在のシーンクラス
	std::unique_ptr<Scene> currentScene = nullptr;

	//ゲームの参照
	Game& game;
	//コンテキストの参照
	GameContext& context;

	//次のシーンを所有しているかを調べる関数
	void CheckNextScene();
	//シーン変更を行う関数
	void ChangeScene();
};