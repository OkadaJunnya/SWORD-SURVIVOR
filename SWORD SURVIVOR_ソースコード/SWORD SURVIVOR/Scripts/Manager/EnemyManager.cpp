#include "EnemyManager.h"

EnemyManager::EnemyManager()
{
}

void EnemyManager::Register(Enemy* _enemy)
{
	enemies.emplace_back(_enemy);
}

void EnemyManager::Update()
{
	//敵の生存フラグがtrueでないオブジェクトを末尾に移動
	auto destroyEnemy = std::remove_if(enemies.begin(), enemies.end(),
		[this](Enemy* enemy) 
		{
			bool enemyDead = false;

			//敵の生存フラグがtrueでないなら
			if (enemy->GetAlive() != true)
			{
				enemyDead = true;

				//キルカウントを増やす
				killedCount++;
			}
			return enemyDead;
		});

	//末尾のオブジェクトを削除
	enemies.erase(destroyEnemy, enemies.end());
}
