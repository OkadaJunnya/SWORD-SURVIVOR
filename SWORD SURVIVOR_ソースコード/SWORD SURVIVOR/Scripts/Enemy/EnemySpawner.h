#pragma once
#include "EnemyFactory.h"
#include "../CoreType/GameObject.h"
#include "../GameMain/Game.h"
#include "../Manager/EffectManager.h"
#include "../Manager/ResorceManager.h"
#include "../Manager/EnemyManager.h"

struct EnemySpawnerData
{
	EnemyType type = EnemyType::Golem;
	int count = 3;
	float interval = 3.0f;
	VECTOR position = VGet(0.0f, 0.0f, 0.0f);
};

class EnemySpawner : public GameObject
{
public:
	EnemySpawner(const EnemySpawnerData _data, Game& _game, EnemyFactory& _enemyFactory,
		EffectManager& _effectManager, ResorceManager& _resorceManager, EnemyManager* _enemyManager = nullptr);
	~EnemySpawner();

	//EnemyManagerを指定する関数
	void SetEnemyManager(EnemyManager* _enemyManager) { enemyManager = _enemyManager; }

private:
	//スポナーデータ
	EnemySpawnerData data;

	//現在の生成数
	int nowCount = 0;
	//エフェクトのID
	int effectID = -1;

	//DestroyFlagをtrueにする時間
	float destroyTime = 2.0f;
	//現在の時間
	float currentTime = 0.0f;

	//スポーン可能かを判定する変数
	bool canSpawn = true;

	//ゲームの参照
	Game& game;
	//エネミーファクトリーの参照
	EnemyFactory& enemyFactory;
	//エネミーマネージャーのポインタ
	EnemyManager* enemyManager = nullptr;
	//エフェクトマネージャーの参照
	EffectManager& effectManager;

	void UpdateObject(const float _gameSpeed) override;

	//生成を行う関数
	void Spawn();
};