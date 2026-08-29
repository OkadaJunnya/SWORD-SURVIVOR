#include "EnemySpawner.h"
#include "../CoreType/Time.h"

EnemySpawner::EnemySpawner(const EnemySpawnerData _data, Game& _game, EnemyFactory& _enemyFactory,
	EffectManager& _effectManager, ResorceManager& _resorceManager, EnemyManager* _enemyManager)
	:game(_game), enemyFactory(_enemyFactory), effectManager(_effectManager)
{
	//データを受け取る
	data = _data;
	enemyManager = _enemyManager;
	SetPosition(data.position);

	//ワープサークルエフェクトを追従させる
	effectID = effectManager.PlayFollow(_resorceManager.GetEffect(EffectID::Spawner), &transform, true);
	//エフェクトのスケールを指定
	effectManager.SetScale(effectID, VGet(250.0f, 50.0f, 250.0f));
}

EnemySpawner::~EnemySpawner()
{
	//エフェクトを止める
	effectManager.Stop(effectID);
}

void EnemySpawner::UpdateObject(const float _gameSpeed)
{
	currentTime += Time::GetDeltaTime();

	//現在の生成数がデータの生成数を超えたら
	if (nowCount >= data.count)
	{
		//スポーンを行わない
		canSpawn = false;
	}

	//一定時間経過したかつ生成可能なら生成
	if (currentTime >= data.interval && canSpawn)
	{
		//時間をリセット
		currentTime = 0.0f;
		Spawn();
	}
	//一定時間経過したかつ生成可能フラグがfalseなら
	else if (currentTime >= destroyTime && !canSpawn)
	{
		//自身を削除
		isDestroy = true;
	}
}

void EnemySpawner::Spawn()
{
	//敵を生成
	auto enemy = enemyFactory.Create(data.type);
	//位置と回転を指定
	enemy->SetPosition(this->GetPosition());
	enemy->SetRotation(this->GetRotation());

	//エネミーマネージャーがあるなら
	if (enemyManager != nullptr)
	{
		//敵をマネージャーに登録
		enemyManager->Register(enemy.get());
	}

	//ゲームに敵オブジェクトを追加
	game.RequestAddObject(std::move(enemy));

	//生成数を増やす
	nowCount++;
}