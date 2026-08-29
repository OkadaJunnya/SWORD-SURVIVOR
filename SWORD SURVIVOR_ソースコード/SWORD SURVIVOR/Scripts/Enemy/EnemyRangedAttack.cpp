#include "EnemyRangedAttack.h"
#include "../Component/OBBComponent.h"
#include "../CoreType/Time.h"

EnemyRangedAttack::EnemyRangedAttack(CollisionManager& _collisionManager, const VECTOR _center, const VECTOR _size)
{
	//コンポーネントの追加を行う
	AddComponent<OBBComponent>(_collisionManager, *this, _center, _size, ColliderTag::EnemyAttack, true);
}

void EnemyRangedAttack::UpdateObject(const float _gameSpeed)
{
	currentTime += Time::GetDeltaTime();

	//生存時間を超えたら
	if (currentTime >= lifeTime)
	{
		//自身を削除
		isDestroy = true;
	}
}
