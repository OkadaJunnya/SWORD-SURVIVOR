#include "WaveManager.h"
#include "../Enemy/EnemySpawner.h"

WaveManager::WaveManager(Game& _game, const std::vector<WaveData>& _datas, EnemyFactory& _enemyFactory,
	EffectManager& _effectManager, ResorceManager& _resorceManager, EnemyManager& _enemyManager)
	:game(_game), enemyFactory(_enemyFactory), effectManager(_effectManager), resorceManager(_resorceManager),
	enemyManager(_enemyManager)
{
	datas = _datas;
}

void WaveManager::Update()
{
	//敵のキルカウントがウェーブの敵の数を超えたら
	if (enemyManager.GetKillCount() >= waveEnemyNum)
	{
		//ウェーブクリア
		isWaveClear = true;
	}

	//ウェーブをクリアしたなら
	if (isWaveClear)
	{
		//次のウェーブを作成
		CreateNextWave();
	}
}

void WaveManager::CreateNextWave()
{
	//現在のウェーブ数がウェーブデータのサイズを超えていないなら
	if (nowWaveCount < datas.size())
	{
		//ウェーブの敵の数をリセット
		waveEnemyNum = 0;
		//敵のキルカウントをリセット
		enemyManager.ResetKillCount();

		//ウェーブデータのスポナーの数だけループ
		for (int i = 0;i < datas[nowWaveCount].spawnerDatas.size();i++)
		{
			//spawnerDataを取得
			EnemySpawnerData spawnerData = datas[nowWaveCount].spawnerDatas[i];

			//スポナー生成
			auto spawner = std::make_unique<EnemySpawner>(spawnerData, game, enemyFactory, effectManager, 
				resorceManager, &enemyManager);

			Quaternion rot = SetQuaternionRotate(DX_PI_F, VGet(0.0f, 1.0f, 0.0f));
			spawner->SetRotation(rot);
			game.RequestAddObject(std::move(spawner));

			//ウェーブの敵の数をスポナーの敵生成回数分増やす
			waveEnemyNum += datas[nowWaveCount].spawnerDatas[i].count;
		}
		//ウェーブクリアフラグをfalseに
		isWaveClear = false;

		//ウェーブ数を増やす
		nowWaveCount++;
	}
	else
	{
		//全てのウェーブクリア
		isAllWaveClear = true;
	}
}
