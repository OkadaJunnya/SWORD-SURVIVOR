#pragma once
#include "../Enemy/Enemy.h"
#include <vector>

class EnemyManager
{
public:
	EnemyManager();

	//エネミーの登録を行う関数
	void Register(Enemy* _enemy);

	//更新処理
	void Update();

	//敵のキルカウントを取得する関数
	int GetKillCount() const { return killedCount; }
	//敵のキルカウントをリセットする関数
	void ResetKillCount() { killedCount = 0; }

	//敵の数を取得する関数
	int GetEnemySize() const { return (int)enemies.size(); }

private:
	//敵のキルカウント
	int killedCount = 0;

	//敵群
	std::vector<Enemy*> enemies;
};