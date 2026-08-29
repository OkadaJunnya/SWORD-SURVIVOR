#pragma once
#include "../Enemy/EnemySpawner.h"
#include "../Enemy/EnemyFactory.h"
#include "../GameMain/Game.h"
#include "../Manager/EffectManager.h"
#include "../Manager/ResorceManager.h"
#include "../Manager/EnemyManager.h"
#include <vector>

struct WaveData
{
	//スポナーデータ群
	std::vector<EnemySpawnerData> spawnerDatas;
};

class WaveManager
{
public:
	WaveManager(Game& _game, const std::vector<WaveData>& _datas, EnemyFactory& _enemyFactory,
		EffectManager& _effectManager, ResorceManager& _resorceManager, EnemyManager& _enemyManager);

	//更新処理
	void Update();

	//全てのウェーブをクリアしたかを判定するフラグを取得する関数
	bool GetAllWaveClear() const { return isAllWaveClear; }

private:
	//現在のウェーブ数
	int nowWaveCount = 0;
	//ウェーブをクリアしたかを判定するフラグ
	bool isWaveClear = false;
	//全てのウェーブをクリアしたかを判定するフラグ
	bool isAllWaveClear = false;
	//ウェーブで出現する敵の数
	int waveEnemyNum = 0;

	//ウェーブデータ群
	std::vector<WaveData> datas;

	//ゲームの参照
	Game& game;
	//エネミーファクトリーの参照
	EnemyFactory& enemyFactory;
	//エフェクトマネージャーの参照
	EffectManager& effectManager;
	//リソースマネージャーの参照
	ResorceManager& resorceManager;
	//エネミーマネージャーの参照
	EnemyManager& enemyManager;

	//次のウェーブを作成する関数
	void CreateNextWave();
};